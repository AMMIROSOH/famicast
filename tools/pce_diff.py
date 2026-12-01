"""Every HuCard in a folder recompiled and run in lockstep with the interpreter.

    python tools/pce_diff.py FOLDER OUT --build DIR [--cc gcc] [--frames N] [--jobs N]

DIR is a gcc or clang build with SYSTEMS=pce. Each game is traced for N frames of
scripted play (pce_headless --play --misses), recompiled (pcerecomp),
compiled, and run for N frames with --diff: the whole machine is compared
after every frame. OUT/diff.csv: the result, the share of CPU cycles run
recompiled, and the size of the generated C. Games already done (OUT/NNN.json)
are kept: delete OUT to run again.
"""
import argparse
import csv
import glob
import json
import os
import re
import subprocess
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXE = ".exe" if os.name == "nt" else ""


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("folder")
    ap.add_argument("out")
    ap.add_argument("--build", required=True)
    ap.add_argument("--cc", default="gcc")
    ap.add_argument("--frames", type=int, default=1800)
    ap.add_argument("--jobs", type=int, default=4)  # a compile can take 1 GB
    a = ap.parse_args()
    out, build = os.path.abspath(a.out), os.path.abspath(a.build)
    os.makedirs(out, exist_ok=True)
    inc = ["-I" + os.path.join(ROOT, d) for d in ("cpu/huc6280", "systems/pce/runtime", "core")]
    libs = [os.path.join(build, p) for p in ("sys_pce/libpcecore.a", "cpu_huc6280/libhuc6280.a", "libcore.a")]

    def game(item):
        i, rom = item
        base = os.path.join(out, "%03d" % i)
        trace, c, exe = base + ".trace", base + ".c", base + EXE
        size = 0
        try:
            for cmd in ([os.path.join(build, "pce_headless" + EXE), rom, str(a.frames), "-", "--play", "--misses", trace],
                        [os.path.join(build, "pcerecomp" + EXE), rom, "-o", c, "--misses", trace],
                        [a.cc, "-O1", "-ffp-contract=off", *inc, os.path.join(ROOT, "systems/pce/tests/headless.c"), c, *libs, *libs, "-lm", "-o", exe]):
                r = subprocess.run(cmd, capture_output=True, text=True, timeout=1200)
                if r.returncode:
                    return [i, os.path.basename(rom), "failed: " + (r.stdout + r.stderr)[-200:], "", ""]
            size = os.path.getsize(c)
            r = subprocess.run([exe, rom, str(a.frames), "-", "--play", "--diff", "--coverage"],
                               capture_output=True, text=True, timeout=1200)
        except subprocess.TimeoutExpired as e:
            return [i, os.path.basename(rom), "timeout: " + str(e.cmd[0]), "", size]
        same = r.returncode == 0 and "no difference" in r.stdout
        share = re.search(r"coverage: ([\d.]+)%", r.stdout)
        for f in (trace, c, exe):
            if same:
                os.remove(f)
        return [i, os.path.basename(rom), "same" if same else (r.stdout + r.stderr)[-200:], share.group(1) if share else "", size]

    def once(item):
        path = os.path.join(out, "%03d.json" % item[0])
        if os.path.exists(path):
            with open(path, encoding="utf-8") as f:
                return json.load(f)
        row = game(item)
        with open(path, "w", encoding="utf-8") as f:
            json.dump(row, f)
        return row

    roms = sorted(glob.glob(os.path.join(glob.escape(a.folder), "*.pce")))
    with ThreadPoolExecutor(a.jobs) as ex:
        rows = list(ex.map(once, enumerate(roms)))
    with open(os.path.join(out, "diff.csv"), "w", newline="", encoding="utf-8") as f:
        csv.writer(f).writerows([["i", "game", "result", "coverage", "c bytes"]] + rows)
    print("no difference: %d of %d" % (sum(r[2] == "same" for r in rows), len(rows)))
    for r in rows:
        if r[2] != "same":
            print(r)
    print("coverage, lowest:")
    for r in sorted((r for r in rows if r[3]), key=lambda r: float(r[3]))[:15]:
        print("  %s%%  %s" % (r[3], r[1]))


if __name__ == "__main__":
    main()
