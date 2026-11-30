"""The PC Engine machine on a HuCard made in the test (systems/pce/tests/machine_test.c):
the VCE, a background tile, the display window, the vblank and timer interrupts."""
import os
import subprocess
import unittest

from tests.games import ROOT, built

BUILD = os.environ.get("NES_BUILD", os.path.join(ROOT, "build"))
EXE = ".exe" if os.name == "nt" else ""
RUNNER = os.path.join(BUILD, "pce_machine_test" + EXE)
PSG = os.path.join(BUILD, "pce_psg_test" + EXE)


@built(RUNNER, "build with SYSTEMS=pce and TESTS=ON first")
class TestMachine(unittest.TestCase):
    def test_machine(self):
        r = subprocess.run([RUNNER], capture_output=True, text=True)
        self.assertEqual(r.returncode, 0, r.stdout + r.stderr)

    def test_psg(self):
        """The PSG on register programs (systems/pce/tests/psg_test.c)."""
        r = subprocess.run([PSG], capture_output=True, text=True)
        self.assertEqual(r.returncode, 0, r.stdout + r.stderr)


if __name__ == "__main__":
    unittest.main()
