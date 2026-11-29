"""Run a bounded headless boot probe for every Neo Geo game set and print
compatibility.md. With --mame, compare the last frame with MAME's snapshot of
the same frame (tools/neogeo_mame_snap.lua writes SNAPS/SET/0000.png, and
the time MAME's calendar started from in SNAPS/SET/rtc.txt). With --aes, run
the sets on the AES (NEOGEO_MODE=aes) and compare with MAME's aes driver, whose
snapshots are SNAPS/SET/aes/0000.png:
    mame aes -cart SET -snapshot_directory SNAPS/SET -autoboot_script neogeo_mame_snap.lua ..."""

import argparse
import os
import struct
import subprocess
import tempfile
import zlib
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

from cps2_rom_audit import read_table
from neogeo_rom_audit import TABLE

BIOS_SETS = {"neogeo", "aes"}
FPS = 59.1856  # 24 MHz / 4 / 384 / 264


def read_ppm(path):
    data = path.read_bytes()
    magic, width, height, depth, pixels = data.split(maxsplit=4)
    if magic != b"P6" or depth != b"255":
        raise ValueError(f"{path}: not an 8-bit P6 PPM")
    return int(width), int(height), pixels[:int(width) * int(height) * 3]


def read_png(path):
    """8-bit RGB or RGBA, non-interlaced: what MAME's snapshots are."""
    data, at, chunks = path.read_bytes(), 8, b""
    width = height = kind = None
    while at < len(data):
        length, tag = struct.unpack(">I4s", data[at:at + 8])
        body = data[at + 8:at + 8 + length]
        if tag == b"IHDR":
            width, height, depth, kind, _, _, interlace = struct.unpack(">IIBBBBB", body)
            if depth != 8 or kind not in (2, 6) or interlace:
                raise ValueError(f"{path}: unsupported PNG")
        elif tag == b"IDAT":
            chunks += body
        at += 12 + length
    raw, size = zlib.decompress(chunks), 3 if kind == 2 else 4
    stride, out, previous = width * size, bytearray(), bytearray(width * size)
    for y in range(height):
        kind_of_filter, line = raw[y * (stride + 1)], bytearray(raw[y * (stride + 1) + 1:(y + 1) * (stride + 1)])
        for x in range(stride):
            a = line[x - size] if x >= size else 0
            b, c = previous[x], previous[x - size] if x >= size else 0
            if kind_of_filter == 1:
                line[x] = (line[x] + a) & 255
            elif kind_of_filter == 2:
                line[x] = (line[x] + b) & 255
            elif kind_of_filter == 3:
                line[x] = (line[x] + (a + b) // 2) & 255
            elif kind_of_filter == 4:
                p = a + b - c
                pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
                line[x] = (line[x] + (a if pa <= pb and pa <= pc else b if pb <= pc else c)) & 255
        out += line if size == 3 else bytes(v for i, v in enumerate(line) if i % 4 != 3)
        previous = line
    return width, height, bytes(out)


def probe(exe, folder, name, frames, mame, aes=False):
    with tempfile.TemporaryDirectory() as scratch:
        last = Path(scratch) / "last.ppm"
        env = {key: value for key, value in os.environ.items() if not key.startswith("NEOGEO_")}
        env.update(NEOGEO_FRAME=str(last), NEOGEO_EVERY=str(frames // 2), NEOGEO_MODE="aes" if aes else "mvs")
        rtc = mame / name / "rtc.txt" if mame else None
        if rtc and rtc.exists():  # MAME's calendar came from the host clock when it ran
            env["NEOGEO_RTC"] = rtc.read_text().strip()
        try:
            result = subprocess.run([str(exe), str(folder), name, str(frames)], capture_output=True,
                                    text=True, errors="replace", env=env, timeout=300)
        except subprocess.TimeoutExpired:
            return "Timeout", "Exceeded the 300-second host limit"
        if result.returncode or not last.exists():
            reason = result.stderr.strip().replace("\n", " ") or f"Runner exit {result.returncode}"
            return ("Undumped chip" if "undumped" in reason else "Failed"), reason
        if "halted" in result.stdout:
            return "Failed", "68000 halted"
        _, _, end = read_ppm(last)
        _, _, middle = read_ppm(Path(f"{last}.{frames // 2:05d}.ppm"))
        if len(set(end[i:i + 3] for i in range(0, len(end), 3))) < 2:
            return "No picture", "uniform last frame"
        status = "Boot progress" if end != middle else "Still picture"
    if not mame:
        return status, ""
    snap = mame / name / ("aes" if aes else "") / "0000.png"
    if not snap.exists():
        return status, "no MAME snapshot"
    width, height, theirs = read_png(snap)
    if len(theirs) != len(end):
        return status, f"MAME snapshot is {width}x{height}"
    same = sum(end[i:i + 3] == theirs[i:i + 3] for i in range(0, len(end), 3)) / (len(end) // 3)
    return status, "matches MAME" if same == 1 else f"{same:.0%} of pixels as MAME"


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("runner", type=Path, help="neogeo_headless")
    cli.add_argument("folder", type=Path, help="directory containing MAME ZIPs")
    cli.add_argument("--seconds", type=int, default=20)
    cli.add_argument("--jobs", type=int, default=4)
    cli.add_argument("--mame", type=Path, help="MAME snapshots, SNAPS/SET/0000.png")
    cli.add_argument("--set", action="append", dest="selected", help="probe a specific set (repeatable)")
    cli.add_argument("--aes", action="store_true", help="the AES console, against MAME's aes driver")
    args = cli.parse_args()
    if not args.runner.is_file() or not args.folder.is_dir():
        cli.error("expected a headless runner executable and ROM folder")
    if args.jobs < 1 or args.seconds < 1:
        cli.error("--jobs and --seconds must be positive")
    games = read_table(TABLE, "neogeo")
    names = args.selected or sorted(n for n in games if n not in BIOS_SETS and not n.startswith("ng_"))
    frames = round(args.seconds * FPS) // 2 * 2
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        results = list(pool.map(lambda n: probe(args.runner.resolve(), args.folder, n, frames, args.mame, args.aes), names))
    counts = Counter(status for status, _ in results)
    print("# Neo Geo AES compatibility\n" if args.aes else "# Neo Geo compatibility\n")
    print(f"Test budget is {frames} frames ({args.seconds} emulated seconds) per set from power-on, with the")
    print("default BIOS" + (" of the AES (NEOGEO_MODE=aes, no memory card)" if args.aes else "") +
          ". Boot progress means the last frame is not one colour and differs from the frame")
    print("halfway through. This probe does not verify gameplay or sound.")
    if args.mame:
        print("The detail column compares the last frame with MAME 0.289's frame of the same number"
              + (", from its aes driver (the cartridge from its neogeo software list)." if args.aes else "."))
    print()
    print(", ".join(f"{count} {status.lower()}" for status, count in sorted(counts.items()))
          + f" across {len(names)} sets.")
    if args.mame:
        print(f"{sum(d == 'matches MAME' for _, d in results)} last frames match MAME pixel for pixel.")
    print("\n| Set | Board | Result | Detail |\n| --- | --- | --- | --- |")
    for name, (status, detail) in zip(names, results):
        print(f"| `{name}` | `{games[name]['machine']}` | {status} | {detail.replace('|', '&#124;')} |")


if __name__ == "__main__":
    main()
