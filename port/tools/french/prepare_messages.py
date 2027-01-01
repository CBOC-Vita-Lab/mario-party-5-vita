#!/usr/bin/env python3
"""Build a USA-indexed French message archive from locally extracted discs.

Matching is intentionally conservative. Ambiguous or changed English messages
require an explicit mapping; a partial archive is never written.
"""
import argparse
import difflib
import hashlib
import json
import struct
from collections import defaultdict
from pathlib import Path


def word(data, off):
    if off < 0 or off + 4 > len(data):
        raise ValueError("message archive offset outside file")
    return struct.unpack_from(">I", data, off)[0]


def read_archive(path):
    data = path.read_bytes()
    count = word(data, 0)
    if not 0 < count <= 4096 or 4 + 4 * count > len(data):
        raise ValueError(f"{path}: invalid bank count")
    starts = [4 + word(data, 4 + bank * 4) for bank in range(count)] + [len(data)]
    if starts[0] < 4 + 4 * count or any(b - a < 4 for a, b in zip(starts, starts[1:])):
        raise ValueError(f"{path}: invalid bank offsets")
    banks = []
    for bank, (start, limit) in enumerate(zip(starts, starts[1:])):
        n = word(data, start)
        base = start + 4
        if n > 65535 or base + n * 4 > limit:
            raise ValueError(f"{path}: invalid message count in bank {bank}")
        offsets = [base + word(data, base + 4 * i) for i in range(n)] + [limit]
        if offsets[0] < base + 4 * n or any(b - a < 5 for a, b in zip(offsets, offsets[1:])):
            raise ValueError(f"{path}: invalid message offsets in bank {bank}")
        messages = []
        for i, (pos, message_limit) in enumerate(zip(offsets, offsets[1:])):
            end = data.find(b"\0", pos + 4, message_limit)
            if end < 0:
                raise ValueError(f"{path}: unterminated message {bank}:{i}")
            messages.append(data[pos:end + 1])
        banks.append(messages)
    return banks


def pack_archive(banks):
    def be(n):
        return struct.pack(">I", n)
    def align(b):
        return b + b"\0" * (-len(b) % 4)
    bank_data = []
    for bank in banks:
        payload = bytearray(4 * len(bank))
        for i, message in enumerate(bank):
            struct.pack_into(">I", payload, i * 4, len(payload))
            payload.extend(align(message))
        bank_data.append(be(len(bank)) + payload)
    payload = bytearray(4 * len(banks))
    for i, bank in enumerate(bank_data):
        struct.pack_into(">I", payload, i * 4, len(payload))
        payload.extend(bank)
    return be(len(banks)) + payload


def insert_arguments(message):
    """Read inserted-message arguments while skipping other two-byte codes."""
    result = set()
    i = 4  # four-byte message header
    while i < len(message) and message[i]:
        code = message[i]
        if code in (14, 28, 30, 31):
            if i + 1 >= len(message) or not message[i + 1]:
                raise ValueError("truncated message control code")
            if code == 31:
                result.add(message[i + 1])
            i += 2
        else:
            i += 1
    return result


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("usa_english", type=Path)
    p.add_argument("europe_english", type=Path)
    p.add_argument("europe_french", type=Path)
    p.add_argument("output", type=Path)
    p.add_argument("--mapping", type=Path, help="JSON object mapping USA bank:entry to EU bank:entry")
    args = p.parse_args()
    if args.output.exists():
        raise FileExistsError(f"refusing to replace existing output: {args.output}")
    usa, eng, fra = (read_archive(f) for f in (args.usa_english, args.europe_english, args.europe_french))
    if [len(b) for b in eng] != [len(b) for b in fra]:
        raise ValueError("European English and French bank layouts differ")
    explicit = json.loads(args.mapping.read_text(encoding="utf-8")) if args.mapping else {}
    provided_arguments = {}
    if "sha256" in explicit:
        actual = [hashlib.sha256(p.read_bytes()).hexdigest() for p in
                  (args.usa_english, args.europe_english, args.europe_french)]
        if actual != explicit["sha256"]:
            raise ValueError("reviewed mappings do not match the supplied disc resources")
        provided_arguments = explicit.get("provided_arguments", {})
        explicit = explicit["mapping"]
    # The European release inserted a bank immediately before US bank 68.
    # Only apply positional matches inside a bank if its surrounding sequence
    # establishes a strong correspondence; changed text is left for review.
    regional = {}
    for b, bank in enumerate(usa):
        eb = b if b < 68 else b + 1
        if eb >= len(eng):
            continue
        us_text = [entry[4:] for entry in bank]
        eu_text = [entry[4:] for entry in eng[eb]]
        alignment = difflib.SequenceMatcher(None, us_text, eu_text, autojunk=False)
        # A short match against a differently sized bank does not establish
        # context for repeated English strings with different translations.
        if len(bank) != len(eng[eb]) or alignment.ratio() < 0.90:
            continue
        for a, c, n in alignment.get_matching_blocks():
            for offset in range(n):
                regional[(b, a + offset)] = (eb, c + offset)
    candidates = defaultdict(dict)
    for b, bank in enumerate(eng):
        for i, msg in enumerate(bank):
            candidates[msg[4:]][fra[b][i]] = (b, i)
    # An English string may occur more than once. It is safe to choose it
    # automatically only when every occurrence has the same French payload.
    unique = {msg: next(iter(matches.values())) for msg, matches in candidates.items() if len(matches) == 1}
    result, missing, extra_arguments = [], [], []
    for b, bank in enumerate(usa):
        output_bank = []
        for i, message in enumerate(bank):
            key = f"{b}:{i}"
            dest = explicit.get(key)
            if dest is not None:
                db, di = map(int, dest.split(":"))
                if db < 0 or di < 0 or db >= len(fra) or di >= len(fra[db]):
                    raise ValueError(f"invalid mapping {key} -> {dest}")
            elif (b, i) in regional:
                db, di = regional[(b, i)]
            elif message[4:] in unique:
                db, di = unique[message[4:]]
            else:
                missing.append(key)
                continue
            translated = fra[db][di]
            extra = insert_arguments(translated) - insert_arguments(message) - set(provided_arguments.get(key, []))
            if extra:
                extra_arguments.append((key, sorted(extra)))
            output_bank.append(translated)
        result.append(output_bank)
    if missing:
        print(f"{len(missing)} of {sum(map(len, usa))} messages need reviewed mappings; no archive written")
        print("Unresolved USA IDs: " + ", ".join(missing))
        return 1
    if extra_arguments:
        print(f"{len(extra_arguments)} messages require additional runtime insertion arguments; no archive written")
        for key, arguments in extra_arguments:
            print(f"{key}: {arguments}")
        return 1
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_bytes(pack_archive(result))
    if read_archive(args.output) != result:
        args.output.unlink()
        raise ValueError("written archive failed round-trip verification")
    print(f"Wrote {sum(map(len, result))} French messages to {args.output}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
