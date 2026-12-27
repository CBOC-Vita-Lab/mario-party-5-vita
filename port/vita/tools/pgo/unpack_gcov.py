#!/usr/bin/env python3
"""Unpack (and optionally merge) flat gcov.bin dumps from Vita into per-TU .gcda files.

Format: repeated [u32_le filename_len][filename bytes][u32_le data_len][gcda bytes]
Default output dir: <mp5-port>/build/pgo/gcc
"""
import argparse
import os
import struct
import sys
from pathlib import Path

GCOV_TAG_OBJECT_SUMMARY = 0xA1000000
GCOV_TAG_FUNCTION = 0x01000000
GCOV_TAG_COUNTER_BASE = 0x01A10000


def _scan_max_counter(payload: bytes) -> int:
    """Scan GCOV_TAG_COUNTER_BASE (0x01a10000) records in a GCC 12+ .gcda file (byte-length records) for max u64 counter."""
    # GCC 12+ .gcda header: magic(4), version(4), stamp(4), checksum(4) = 16 bytes
    if len(payload) < 16 or payload[:4] != b"adcg":
        return 0
    off = 16
    n = len(payload)
    best = 0
    while off + 8 <= n:
        tag, length = struct.unpack_from("<Ii", payload, off)
        off += 8
        if length < 0:
            # GCC 12+ all-zero counter shorthand: negative byte count means 0 payload bytes follow.
            continue
        if off + length > n:
            break
        if tag == GCOV_TAG_COUNTER_BASE and length >= 8 and (length % 8) == 0:
            for i in range(0, length, 8):
                (v,) = struct.unpack_from("<Q", payload, off + i)
                if v < 0x7FFFFFFF and v > best:
                    best = v
        off += length
    return best


def _ensure_object_summary(payload: bytes, global_sum_max: int, runs: int = 1) -> bytes:
    """Insert GCOV_TAG_OBJECT_SUMMARY (0xA1000000, len=8 bytes: runs, sum_max) after 16-byte header if missing.

    Without OBJECT_SUMMARY (__gcov_info_to_gcda does not emit one), GCC silently drops every function profile
    and emits zero .text.hot.* sections while still enabling -funroll-loops.
    """
    if len(payload) < 16 or payload[:4] != b"adcg":
        return payload
    sum_max = min(max(global_sum_max, 1), 0xFFFFFFFF)
    runs_clamped = min(max(runs, 1), 0xFFFFFFFF)
    summary = struct.pack("<IIII", GCOV_TAG_OBJECT_SUMMARY, 8, runs_clamped, sum_max)
    if len(payload) >= 24:
        (first_tag,) = struct.unpack_from("<I", payload, 16)
        if first_tag == GCOV_TAG_OBJECT_SUMMARY:
            return payload[:16] + summary + payload[32:]
    return payload[:16] + summary + payload[16:]


def _iter_records(payload: bytes):
    off = 16
    n = len(payload)
    while off + 8 <= n:
        tag, length = struct.unpack_from("<Ii", payload, off)
        off += 8
        if length < 0:
            yield tag, length, b""
            continue
        if off + length > n:
            raise ValueError("truncated gcov record")
        yield tag, length, payload[off : off + length]
        off += length
    if off != n:
        raise ValueError("trailing bytes in gcda payload")


def _merge_gcda(a: bytes, b: bytes, norm: Path) -> bytes:
    """Merge two GCC 12+ .gcda payloads for the same TU by summing arc counters."""
    if len(a) < 16 or len(b) < 16 or a[:4] != b"adcg" or b[:4] != b"adcg":
        return b if _scan_max_counter(b) >= _scan_max_counter(a) else a
    if a[:16] != b[:16]:
        print(f"warning: header mismatch merging {norm}; keeping higher-count dump", file=sys.stderr)
        return b if _scan_max_counter(b) >= _scan_max_counter(a) else a

    try:
        recs_a = [r for r in _iter_records(a) if r[0] != GCOV_TAG_OBJECT_SUMMARY]
        recs_b = [r for r in _iter_records(b) if r[0] != GCOV_TAG_OBJECT_SUMMARY]
    except ValueError:
        return b if _scan_max_counter(b) >= _scan_max_counter(a) else a

    if len(recs_a) != len(recs_b):
        print(f"warning: record count mismatch merging {norm}; keeping higher-count dump", file=sys.stderr)
        return b if _scan_max_counter(b) >= _scan_max_counter(a) else a

    out = bytearray(a[:16])
    for (ta, la, pa), (tb, lb, pb) in zip(recs_a, recs_b):
        if ta != tb:
            print(f"warning: tag mismatch merging {norm}; keeping higher-count dump", file=sys.stderr)
            return b if _scan_max_counter(b) >= _scan_max_counter(a) else a
        if ta == GCOV_TAG_FUNCTION:
            if la != lb or pa != pb:
                print(f"warning: function metadata mismatch merging {norm}; keeping higher-count dump", file=sys.stderr)
                return b if _scan_max_counter(b) >= _scan_max_counter(a) else a
            out += struct.pack("<Ii", ta, la) + pa
        elif ta == GCOV_TAG_COUNTER_BASE:
            ba = -la if la < 0 else la
            bb = -lb if lb < 0 else lb
            if ba != bb or (ba % 8) != 0:
                print(f"warning: counter size mismatch merging {norm}; keeping higher-count dump", file=sys.stderr)
                return b if _scan_max_counter(b) >= _scan_max_counter(a) else a
            if la < 0 and lb < 0:
                out += struct.pack("<Ii", ta, la)
            elif la < 0:
                out += struct.pack("<Ii", tb, lb) + pb
            elif lb < 0:
                out += struct.pack("<Ii", ta, la) + pa
            else:
                out += struct.pack("<Ii", ta, ba)
                for off in range(0, ba, 8):
                    (va,) = struct.unpack_from("<Q", pa, off)
                    (vb,) = struct.unpack_from("<Q", pb, off)
                    out += struct.pack("<Q", min(va + vb, 0xFFFFFFFFFFFFFFFF))
        else:
            print(f"warning: unsupported tag 0x{ta:08x} merging {norm}; keeping higher-count dump", file=sys.stderr)
            return b if _scan_max_counter(b) >= _scan_max_counter(a) else a
    return bytes(out)


def _read_gcov_bin(src_path: Path) -> list[tuple[Path, bytes]]:
    data = src_path.read_bytes()
    off = 0
    n = len(data)
    entries: list[tuple[Path, bytes]] = []
    while off < n:
        if off + 4 > n:
            raise ValueError(f"{src_path}: truncated filename_len at offset {off}")
        (fn_len,) = struct.unpack_from("<I", data, off)
        off += 4
        if off + fn_len + 4 > n:
            raise ValueError(f"{src_path}: truncated filename/data_len at offset {off}")
        fn = data[off : off + fn_len].decode("utf-8", errors="strict")
        off += fn_len
        (gcda_len,) = struct.unpack_from("<I", data, off)
        off += 4
        if off + gcda_len > n:
            raise ValueError(f"{src_path}: truncated gcda payload ({gcda_len} bytes) at offset {off}")
        payload = data[off : off + gcda_len]
        off += gcda_len

        is_abs = fn.startswith("/")
        rel = fn.lstrip("/")
        norm_rel = os.path.normpath(rel)
        norm_path = Path(norm_rel)
        if not rel or norm_rel in (".", "") or norm_path.is_absolute() or ".." in norm_path.parts:
            raise ValueError(f"unsafe path in {src_path}: {fn!r}")
        canon = ("/" + norm_rel.replace(os.sep, "/")) if is_abs else norm_rel.replace(os.sep, "/")
        mangled = Path(canon.replace("/", "#"))
        entries.append((mangled, payload))
    return entries


def unpack(src_paths: list[Path], out_dir: Path, clean: bool = True) -> tuple[int, int]:
    if clean and out_dir.exists():
        for p in out_dir.rglob("*.gcda"):
            p.unlink()

    merged: dict[Path, bytes] = {}
    for src_path in src_paths:
        for norm, payload in _read_gcov_bin(src_path):
            if norm in merged:
                merged[norm] = _merge_gcda(merged[norm], payload, norm)
            else:
                merged[norm] = payload

    global_max = 0
    for payload in merged.values():
        m = _scan_max_counter(payload)
        if m > global_max:
            global_max = m

    count = 0
    total_gcda = 0
    runs = len(src_paths)
    for norm, payload in merged.items():
        fixed = _ensure_object_summary(payload, global_max, runs=runs)
        dst = out_dir / norm
        dst.parent.mkdir(parents=True, exist_ok=True)
        dst.write_bytes(fixed)
        count += 1
        total_gcda += len(fixed)
    print(f"Injected OBJECT_SUMMARY (runs={runs}, sum_max={global_max}) across {count} .gcda files")
    return count, total_gcda


def main() -> None:
    default_out = Path(__file__).resolve().parents[4] / "build" / "pgo" / "gcc"
    ap = argparse.ArgumentParser(description="Unpack (and merge) Vita gcov.bin dump(s) into .gcda tree")
    ap.add_argument("inputs", nargs="+", type=Path, help="Path(s) to gcov.bin (or '<gcov.bin> <out_dir>')")
    ap.add_argument("-o", "--out-dir", type=Path, default=None, help=f"Output root (default: {default_out})")
    ap.add_argument("--no-clean", action="store_true", help="Do not delete existing *.gcda under out_dir first")
    args = ap.parse_args()

    inputs: list[Path] = list(args.inputs)
    out_dir = args.out_dir
    # Backwards-compatible two-positional invocation: unpack_gcov.py <gcov.bin> <out_dir>
    if out_dir is None and len(inputs) == 2 and (inputs[1].is_dir() or (not inputs[1].exists() and inputs[1].suffix != ".bin")):
        out_dir = inputs.pop()
    if out_dir is None:
        out_dir = default_out

    count, total_gcda = unpack(inputs, out_dir, clean=not args.no_clean)
    print(f"Unpacked {count} .gcda files ({total_gcda} bytes) from {len(inputs)} dump(s) into {out_dir}")


if __name__ == "__main__":
    main()
