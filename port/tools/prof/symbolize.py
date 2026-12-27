#!/usr/bin/env python3
"""Reads what a Vita run with MP5_SAMPLER=1 / MP5_PROF=1 left behind and names the functions.

  symbolize.py bin   ELF sampler-N.bin [more.bin ...] [--top 25] [--nm arm-vita-eabi-nm]
        pc / lr histogram of each file (layout: port/gx/vgx/include/port/sampler_hist.h), per thread, with the game-phase split of the game thread.
        ELF = the UNSTRIPPED elf of the same build (build/vita/mp5_vita, the one vita-elf-create reads), not eboot.bin.
  symbolize.py log   ELF log.txt [--nm ...]
        the "[prof]" lines of log.txt: top processes "fn=0x..." turned into symbols (the load offset is taken from the "[prof] on: anchor PortProfInit=0x.." line)
        and a per-overlay average of the phase table.
Needs only python3 and a binutils nm (the Vita SDK's arm-vita-eabi-nm, else nm)."""
import argparse, re, struct, subprocess, sys, bisect, shutil, collections

PHASES = ["none", "frame/other", "pre", "logic", "gamemes", "3d", "motion", "draw", "post", "hook", "shadow", "spr", "wipe", "fonts", "audio", "gxsub", "pace"]
# the phase word in a sample is ProfPhase+1 (0 = outside every phase); ProfPhase order is port/prof_phase.h

def load_syms(elf, nm):
    nm = nm or shutil.which("arm-vita-eabi-nm") or "/build/vitasdk-dl/vitasdk/bin/arm-vita-eabi-nm" or "nm"
    out = subprocess.run([nm, "-C", "-n", "--defined-only", elf], capture_output=True, text=True, check=True).stdout
    addrs, names = [], []
    for ln in out.splitlines():
        m = re.match(r"([0-9a-fA-F]+) (\w) (.+)$", ln)
        if m and m.group(2) in "tTwW":
            addrs.append(int(m.group(1), 16)); names.append(m.group(3))
    anchors = {}
    for a, n in zip(addrs, names):
        anchors[n.split("(")[0]] = a
    return addrs, names, anchors

def lookup(addrs, names, a):
    i = bisect.bisect_right(addrs, a & ~1) - 1
    if i < 0: return "?"
    off = (a & ~1) - addrs[i]
    return f"{names[i]}+0x{off:x}" if off else names[i]

def cmd_bin(args):
    addrs, names, anchors = load_syms(args.elf, args.nm)
    for path in args.files:
        d = open(path, "rb").read()
        if d[:8] != b"GXVSAMP1": print(f"{path}: not a sampler bin"); continue
        fixed = struct.unpack_from("<15I", d, 8)
        (version, index, period, interval_ms, window_ms, text_base, text_size, anchor, n, dropped, run, wait, failed, pcw, lrw) = fixed
        stage = d[68:116].split(b"\0")[0].decode(); aname = d[116:148].split(b"\0")[0].decode()
        slots = []
        for s in range(12):
            uid, used, stops, hold, holdmax, fails = struct.unpack_from("<6I", d, 148 + s * 48)
            nm = d[148 + s * 48 + 24:148 + s * 48 + 48].split(b"\0")[0].decode()
            slots.append((used, nm, stops, hold, holdmax))
        off = 148 + 12 * 48
        base = anchors.get(aname)
        shift = (anchor - base) if base is not None else 0
        print(f"== {path}: {interval_ms} ms interval, window {window_ms} ms, {stage}, period {period} us, {run} run + {wait} wait samples, {n} entries, {dropped} dropped, {failed} failed; load offset {shift:+#x}")
        per = collections.defaultdict(collections.Counter); waits = collections.defaultdict(collections.Counter); phase = collections.Counter()
        callers = collections.defaultdict(collections.Counter)
        for i in range(n):
            pc, lr, meta, cnt = struct.unpack_from("<4I", d, off + 16 * i)
            slot, kind, aux = meta & 0xFF, (meta >> 8) & 1, meta >> 16
            if kind == 0:
                f = lookup(addrs, names, pc - shift)
                fn = f.split("+0x")[0]
                per[slot][fn] += cnt
                callers[(slot, fn)][lookup(addrs, names, lr - shift).split("+0x")[0] if lr else "-"] += cnt
                if slots[slot][1] == "game": phase[aux] += cnt
            else:
                waits[slot][aux] += cnt
        for s, (used, nm, stops, hold, holdmax) in enumerate(slots):
            if not used: continue
            tot = sum(per[s].values()); wt = sum(waits[s].values())
            print(f"-- thread {nm}: {tot} running, {wt} waiting ({100.0*tot/max(1,tot+wt):.0f}% busy); stopped {stops}x avg {hold//max(1,stops)} us max {holdmax} us")
            if wt: print("   waits by type: " + ", ".join(f"type {t}: {c}" for t, c in waits[s].most_common(6)) + "  (SceThreadmgr wait-type ids; 0xFFFF = ready but not scheduled)")
            for fn, c in per[s].most_common(args.top):
                top_caller = callers[(s, fn)].most_common(1)[0]
                print(f"   {100.0*c/max(1,tot):5.1f}%  {c:6d}  {fn}   <- {top_caller[0]}")
        if phase:
            gt = sum(phase.values())
            print("-- game thread by phase (running samples): " + ", ".join(f"{PHASES[p] if p < len(PHASES) else p} {100.0*c/gt:.0f}%" for p, c in phase.most_common()))

def cmd_log(args):
    addrs, names, anchors = load_syms(args.elf, args.nm)
    shift = 0
    ovl = collections.defaultdict(lambda: collections.defaultdict(float)); cnt = collections.Counter()
    lines = []
    for ln in open(args.log, errors="replace"):
        ln = ln.rstrip("\n")
        if ln.startswith("[prof]+") and lines: lines[-1] += ln[7:]   # the Vita prints a long line in pieces
        else: lines.append(ln)
    for ln in lines:
        m = re.search(r"\[prof\] on: anchor PortProfInit=(0x[0-9a-fA-F]+|\(?[0-9a-fA-F]+\)?)", ln)
        if m and "PortProfInit" in anchors:
            shift = int(m.group(1).strip("()"), 16) - anchors["PortProfInit"]; print(f"load offset {shift:+#x}"); continue
        if not ln.startswith("[prof] ovl="): 
            if ln.startswith("[prof] layers"): print(ln.rstrip())
            continue
        def sym(mm):
            return lookup(addrs, names, int(mm.group(1), 16) - shift) + mm.group(2)
        out = re.sub(r"(0x[0-9a-f]+)(=[\d.]+/)", sym, ln.rstrip())
        print(out)
        o = re.search(r"ovl=(-?\d+)", ln).group(1)
        for k, v in re.findall(r" ([a-z0-9]+)=([\d.]+)(?= |\()", ln.split("| procs:")[0]):
            if k in ("ovl", "f", "fps"): continue
            ovl[o][k] += float(v)
        cnt[o] += 1
    print("\nper-overlay mean of the once-per-second lines (ms per frame):")
    for o in ovl:
        print(f" ovl{o} ({cnt[o]} s): " + " ".join(f"{k}={v/cnt[o]:.2f}" for k, v in ovl[o].items()))

def cmd_perf(args):
    """Mean of the "[perf]" lines (MP5_PERF=1) per overlay, ms per logic step."""
    acc = collections.defaultdict(lambda: collections.defaultdict(float)); cnt = collections.Counter(); ovl = None
    for ln in open(args.log, errors="replace"):
        if not ln.startswith("[perf] "): continue
        m = re.match(r"\[perf\] ovl=(-?\d+) ", ln)
        if m: ovl = int(m.group(1)); cnt[ovl] += 1
        if ovl is None: continue
        pre = ""
        for part in ln.split("|"):
            if part.strip().startswith("blocked-in"): pre = "in-"
            for k, v in re.findall(r"([A-Za-z][\w-]*)=(-?[\d.]+)", part):
                if k != "ovl": acc[ovl][pre + k] += float(v)
    for o in acc:
        print(f"ovl{o} ({cnt[o]} s): " + " ".join(f"{k}={v/cnt[o]:.2f}" for k, v in acc[o].items()))

ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
sp = ap.add_subparsers(dest="cmd", required=True)
b = sp.add_parser("bin"); b.add_argument("elf"); b.add_argument("files", nargs="+"); b.add_argument("--top", type=int, default=25); b.add_argument("--nm"); b.set_defaults(f=cmd_bin)
l = sp.add_parser("log"); l.add_argument("elf"); l.add_argument("log"); l.add_argument("--nm"); l.set_defaults(f=cmd_log)
q = sp.add_parser("perf"); q.add_argument("log"); q.set_defaults(f=cmd_perf)
a = ap.parse_args(); a.f(a)
