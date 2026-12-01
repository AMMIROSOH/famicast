"""Compare steady-state pixels from a synthetic 5200 cartridge in Retrocast and MAME."""
import argparse
from pathlib import Path
import struct
import subprocess
import tempfile
from zipfile import ZipFile


def make_images():
    code = bytearray()

    def store(addr, value):
        code.extend((0xA9, value, 0x8D, addr & 255, addr >> 8))

    # One blank instruction, five normal-width mode E lines, then JVB.
    for offset, value in enumerate((0x70, 0x4E, 0, 3, 14, 14, 14, 14, 0x41, 0, 2)):
        store(0x200 + offset, value)
    for addr in (0x305, 0x330, 0x358, 0x380, 0x3A8):
        store(addr, 0x55)
    for addr, value in ((0xC01A, 0x24), (0xC016, 0x48), (0xD402, 0), (0xD403, 2),
                        (0xD400, 0x22), (0xC000, 0x50), (0xC008, 0),
                        (0xC00D, 0x80), (0xC012, 0x6A), (0xC01B, 1)):
        store(addr, value)
    loop = 0x8000 + len(code)
    code.extend((0x4C, loop & 255, loop >> 8))
    bios = bytearray(2048)
    bios[:3] = bytes((0x4C, 0, 0x80))
    bios[0x7FC:0x7FE] = bytes((0, 0xF8))
    rom = bytearray(32768)
    rom[0x4000:0x4000 + len(code)] = code
    rom[-2:] = bytes((0, 0x80))
    return bios, rom


CAPTURE = """
local n = 0
local f = assert(io.open("reference.raw", "wb"))
emu.register_frame_done(function()
    local pixels, w, h = manager.machine.screens[":screen"]:pixels()
    f:write(string.pack("<I4I4", w, h), pixels)
    n = n + 1
    if n == 16 then f:close(); manager.machine:exit() end
end)
"""


def compare(ours, reference):
    width, height = 335, 239
    ref_stride = 8 + width * height * 4
    our_stride = 384 * 240
    if len(ours) != our_stride * 16 or len(reference) != ref_stride * 16:
        raise ValueError("unexpected capture size")
    # MAME's RGB capture starts 24 pixels and 7 scanlines into Retrocast's
    # playfield. Its bottom 7 rows are blanking outside the shared region.
    palette = {0x24: 0xFF753900, 0x48: 0xFFC66383, 0x6A: 0xFFC588ED}
    for frame in range(1, 16):
        ref_base = frame * ref_stride
        if struct.unpack_from("<II", reference, ref_base) != (width, height):
            raise ValueError("unexpected MAME crop")
        for y in range(232):
            ref_line = struct.unpack_from(f"<{width}I", reference, ref_base + 8 + y * width * 4)
            start = frame * our_stride + (y + 7) * 384 + 24
            line = ours[start:start + width]
            if tuple(palette.get(code) for code in line) != ref_line:
                raise ValueError(f"pixel mismatch in frame {frame + 1}, row {y}")
    print("15/15 steady-state frames match on the shared 335 x 232 region")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("mame", type=Path)
    parser.add_argument("retrocast", type=Path, help="path to atari5200_headless")
    parser.add_argument("--diff", action="store_true", help="also check a recompile in lockstep")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as directory:
        root = Path(directory)
        bios, rom = make_images()
        (root / "synthetic.bin").write_bytes(bios)
        (root / "synthetic.a52").write_bytes(rom)
        (root / "capture.lua").write_text(CAPTURE, encoding="utf-8")
        with ZipFile(root / "a5200.zip", "w") as archive:
            archive.writestr("co19156.u8", bios)
        subprocess.run(
            [args.mame.resolve(), "a5200", "-rompath", ".", "-cart", "synthetic.a52",
             "-video", "none", "-sound", "none", "-nothrottle", "-autoboot_delay", "0",
             "-autoboot_script", "capture.lua", "-seconds_to_run", "2"],
            cwd=root, check=True, timeout=30,
        )
        subprocess.run(
            [args.retrocast.resolve(), "synthetic.bin", "synthetic.a52", "16", "retrocast.raw", *(["--diff"] if args.diff else [])],
            cwd=root, check=True, timeout=30,
        )
        compare((root / "retrocast.raw").read_bytes(), (root / "reference.raw").read_bytes())


if __name__ == "__main__":
    main()
