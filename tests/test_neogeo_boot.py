import struct
import sys
import tempfile
import unittest
import zlib
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from neogeo_boot import read_png, read_ppm  # noqa: E402


def png(width, height, kind, rows):
    def chunk(tag, body):
        return struct.pack(">I", len(body)) + tag + body + struct.pack(">I", zlib.crc32(tag + body))
    header = struct.pack(">IIBBBBB", width, height, 8, kind, 0, 0, 0)
    return (b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", header)
            + chunk(b"IDAT", zlib.compress(b"".join(rows))) + chunk(b"IEND", b""))


class ReadImages(unittest.TestCase):
    def test_png_filters_and_alpha(self):
        # 2x2 RGBA: row 0 Sub-filtered, row 1 Paeth-filtered, alpha dropped
        rows = [bytes([1, 10, 20, 30, 255, 5, 5, 5, 255]),
                bytes([4, 1, 1, 1, 0, 2, 2, 2, 0])]
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "a.png"
            path.write_bytes(png(2, 2, 6, rows))
            self.assertEqual(read_png(path), (2, 2, bytes([10, 20, 30, 15, 25, 35, 11, 21, 31, 17, 27, 37])))

    def test_ppm(self):
        with tempfile.TemporaryDirectory() as folder:
            path = Path(folder) / "a.ppm"
            path.write_bytes(b"P6\n1 1\n255\n\x01\x02\x03")
            self.assertEqual(read_ppm(path), (1, 1, b"\x01\x02\x03"))


if __name__ == "__main__":
    unittest.main()
