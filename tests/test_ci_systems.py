"""tools/ci_systems.py: which systems a change selects for CI."""
import os
import sys
import unittest

from tests.games import ROOT

sys.path.insert(0, os.path.join(ROOT, "tools"))
from ci_systems import systems_for  # noqa: E402


class TestCiSystems(unittest.TestCase):
    def test_own_folder_selects_one_system(self):
        self.assertEqual(systems_for(["systems/gb/runtime/ppu.c", "tests/gb/test_ppu.py"]), ["gb"])
        self.assertEqual(systems_for(["systems/nes/runtime/apu.c"]), ["nes"])
        self.assertEqual(systems_for(["systems/atari2600/runtime/cart.c"]), ["atari2600", "atari7800"])
        self.assertEqual(systems_for(["systems/atari7800/runtime/maria.c"]), ["atari7800"])
        self.assertEqual(systems_for(["systems/atari5200/runtime/antic.c"]), ["atari5200"])
        self.assertEqual(systems_for(["systems/mastersystem/runtime/sms.c", "tests/mastersystem/test_sms.py"]), ["mastersystem"])
        self.assertEqual(systems_for(["systems/cps1/runtime/load.c", "tests/cps1/test_cps1.py"]), ["cps1"])

    def test_docs_select_nothing(self):
        self.assertEqual(systems_for(["README.md", "systems/nes/README.md", "docs/roadmap.md", "dist/README.txt"]), [])

    def test_shared_code_selects_every_system(self):
        for f in ("core/frontend/sdl3_main.c", "CMakeLists.txt", "tests/fetch_test_roms.py", ".github/workflows/ci.yml"):
            self.assertEqual(systems_for([f, "systems/gb/runtime/gb.c"]), ["nes", "gb", "genesis", "atari2600", "atari7800", "atari5200", "mastersystem", "cps1", "pce"], f)

    def test_cpu_folder_selects_its_systems(self):
        self.assertEqual(systems_for(["cpu/6502/c6502.c"]), ["nes", "atari2600", "atari7800", "atari5200"])
        self.assertEqual(systems_for(["cpu/sm83/sm83_ops.h", "systems/gb/runtime/gb.c"]), ["gb"])
        self.assertEqual(systems_for(["cpu/6502/ops.c", "cpu/sm83/sm83.c"]), ["nes", "gb", "atari2600", "atari7800", "atari5200"])
        self.assertEqual(systems_for(["cpu/z80/z80.c"]), ["genesis", "mastersystem", "cps1"])
        self.assertEqual(systems_for(["cpu/z80/z80_ops.h", "cpu/sm83/sm83.c"]), ["gb", "genesis", "mastersystem", "cps1"])
        self.assertEqual(systems_for(["cpu/README.md"]), [])
        self.assertEqual(systems_for(["cpu/m68k/m68k.c"]), ["genesis", "cps1"])
        self.assertEqual(systems_for(["cpu/huc6280/huc6280.c"]), ["pce"])

    def test_unknown_cpu_selects_every_system(self):
        for f in ("cpu/arm7/arm7.c", "cpu/CMakeLists.txt"):
            self.assertEqual(systems_for([f]), ["nes", "gb", "genesis", "atari2600", "atari7800", "atari5200", "mastersystem", "cps1", "pce"], f)

    def test_two_systems(self):
        self.assertEqual(systems_for(["systems/gb/runtime/gb.c", "systems/nes/runtime/nes.c"]), ["nes", "gb"])


if __name__ == "__main__":
    unittest.main()
