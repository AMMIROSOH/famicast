"""HuC6280 interpreter vs SingleStepTests huc6280 (cpu/huc6280/huc6280_tests.c).

Needs the C build (huc6280_tests) and the tests: python tests/fetch_test_roms.py
--sst-huc6280 (files not downloaded are skipped; PCE_SST_REQUIRED=1 fails
instead). Every opcode is checked on registers, MPRs, RAM, the cycle count
and every cycle's bus access; all 2,500 tests of each are expected to pass.
"""
import os
import subprocess
import unittest

from tests.fetch_test_roms import ROMS
from tests.games import ROOT, built

BUILD = os.environ.get("NES_BUILD", os.path.join(ROOT, "build"))
EXE = ".exe" if os.name == "nt" else ""
RUNNER = os.path.join(BUILD, "huc6280_tests" + EXE)


@built(RUNNER, "build with SYSTEMS=pce and TESTS=ON first")
class TestSingleStepHuc6280(unittest.TestCase):
    def test_every_opcode(self):
        required = os.environ.get("PCE_SST_REQUIRED") == "1"
        paths = [os.path.join(ROMS, "sst_huc6280", "%02x.bin" % op) for op in range(256)]
        missing = [p for p in paths if not os.path.exists(p)]
        if missing and required:
            self.fail("missing %d files, e.g. %s" % (len(missing), missing[0]))
        present = [p for p in paths if os.path.exists(p)]
        if not present:
            self.skipTest("python tests/fetch_test_roms.py --sst-huc6280")
        r = subprocess.run([RUNNER] + present, capture_output=True, text=True)
        self.assertEqual(r.returncode, 0, r.stdout + r.stderr)

    def test_self(self):
        """What the corpus does not cover: reset, interrupts, CLI's delay."""
        r = subprocess.run([RUNNER, "self"], capture_output=True, text=True)
        self.assertEqual(r.returncode, 0, r.stdout + r.stderr)


if __name__ == "__main__":
    unittest.main()
