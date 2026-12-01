"""Every HuCard in a folder against MAME: frame 1200 from pce_headless and from
MAME's pce (tg16 for "(USA" names), and how much of the picture matches.

    python tools/pce_boot.py FOLDER OUT --headless PATH --mame DIR [--frames N]

FOLDER holds .pce files (the library's .7z unpacked). OUT gets ours/, mame/
and boot.csv: per game the share of pixels within 12 of MAME's per channel
(MAME's 3-to-8-bit colour levels differ slightly), the mean difference, and
the alignment found (MAME pixels per ours, x offset, line offset). MAME's
snapshot is 1088 wide with the border; ours is the display at its own width.
Runs that exist are reused: delete OUT to run again.
"""
import argparse
import csv
import glob
import os
import subprocess
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
TOLERANCE = 12


def compare(ours, mame):
    """(match, mean difference, k, x, dy) for two RGB arrays (numpy, h x w x 3):
    MAME's columns k apart from x, lines shifted by dy, as best they fit."""
    import numpy as np
    o, m = ours.astype(np.int16), mame.astype(np.int16)
    h, w = o.shape[:2]
    best = (1e9, 0, 0, 0)
    for k in (2, 3, 4):
        # MAME's snapshot can clip an edge. Require 95% horizontal overlap.
        margin = w // 20 * k
        if (w - w // 20) * k > m.shape[1]:
            continue
        for x in range(-margin, m.shape[1] - w * k + margin + 1, 2):
            left = max(0, (-x + k - 1) // k)
            mm = m[:, x + left * k:x + w * k:k]
            visible = o[:, left:left + mm.shape[1]]
            for dy in range(-12, 13):
                a = visible[max(0, dy):h + min(0, dy):4, ::4]
                b = mm[max(0, -dy):h + min(0, -dy):4, ::4]
                d = np.abs(a - b).mean()
                if d < best[0]:
                    best = (d, k, x, dy)
    _, k, x, dy = best
    left = max(0, (-x + k - 1) // k)
    mm = m[:, x + left * k:x + w * k:k]
    o = o[:, left:left + mm.shape[1]]
    a, b = o[max(0, dy):h + min(0, dy)], mm[max(0, -dy):h + min(0, -dy)]
    diff = np.abs(a - b)
    return float((diff.max(2) <= TOLERANCE).mean()), float(diff.mean()), k, x, dy


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("folder")
    ap.add_argument("out")
    ap.add_argument("--headless", required=True)
    ap.add_argument("--mame", required=True, help="the folder with mame(.exe)")
    ap.add_argument("--frames", type=int, default=1200)
    a = ap.parse_args()
    import numpy as np
    from PIL import Image
    games = sorted(glob.glob(os.path.join(a.folder, "*.pce")))
    for d in ("ours", "mame", "cfg", "nvram"):
        os.makedirs(os.path.join(a.out, d), exist_ok=True)
    exe = os.path.join(a.mame, "mame.exe" if os.name == "nt" else "mame")
    env = dict(os.environ, PCE_SNAP_FRAME=str(a.frames))

    def ours(i):
        out = os.path.join(a.out, "ours", "%03d.ppm" % i)
        if not os.path.exists(out):
            subprocess.run([a.headless, games[i], str(a.frames), out], capture_output=True, timeout=300)
        return out if os.path.exists(out) else None

    def mame(i):
        d = os.path.join(a.out, "mame", "%03d" % i)
        if not glob.glob(os.path.join(d, "*.png")):
            driver = "tg16" if "(USA" in os.path.basename(games[i]) else "pce"
            subprocess.run([exe, driver, "-cart", games[i], "-snapshot_directory", d, "-snapname", "s",
                            "-video", "none", "-sound", "none", "-nothrottle", "-skip_gameinfo",
                            "-seconds_to_run", str(a.frames // 20 + 30),
                            "-cfg_directory", os.path.join(a.out, "cfg"),
                            "-nvram_directory", os.path.join(a.out, "nvram", "%03d" % i),  # each starts empty
                            "-autoboot_script", os.path.join(HERE, "pce_mame_snap.lua")],
                           cwd=a.mame, capture_output=True, timeout=600, env=env)
        found = glob.glob(os.path.join(d, "*.png"))
        return found[0] if found else None

    with ThreadPoolExecutor(8) as ex:
        o_paths = list(ex.map(ours, range(len(games))))
    with ThreadPoolExecutor(6) as ex:
        m_paths = list(ex.map(mame, range(len(games))))
    rows = []
    matches = []
    for i, g in enumerate(games):
        if not o_paths[i] or not m_paths[i]:
            rows.append([i, os.path.basename(g), "", "", "", "", "", "no picture"])
            continue
        o = np.asarray(Image.open(o_paths[i]).convert("RGB"))
        m = np.asarray(Image.open(m_paths[i]).convert("RGB"))
        match, diff, k, x, dy = compare(o, m)
        matches.append(match)
        rows.append([i, os.path.basename(g), "%.3f" % match, "%.1f" % diff, k, x, dy, "" if o.std() else "blank"])
    with open(os.path.join(a.out, "boot.csv"), "w", newline="", encoding="utf-8") as f:
        csv.writer(f).writerows([["i", "game", "match", "diff", "k", "x", "dy", "note"]] + rows)
    for t in (1.0, 0.95, 0.5):
        print("match >= %.2f: %d of %d" % (t, sum(v >= t for v in matches), len(rows)))


if __name__ == "__main__":
    main()
