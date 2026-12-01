"""The HuC6280 recompiler against the interpreter, in lockstep: a HuCard of
random instructions made at build time (systems/pce/tests/random_rom.c)."""
import os
import re
import subprocess
import unittest

from tests.games import ROOT, built

BUILD = os.environ.get("NES_BUILD", os.path.join(ROOT, "build"))
EXE = ".exe" if os.name == "nt" else ""
RUNNER = os.path.join(BUILD, "pcetest_random_headless" + EXE)
ROM = os.path.join(BUILD, "gen", "pcetest_random.pce")


@built(RUNNER, "build with SYSTEMS=pce and TESTS=ON first")
class TestRecompiledRandom(unittest.TestCase):
    def test_lockstep(self):
        r = subprocess.run([RUNNER, ROM, "300", "-", "--diff", "--coverage"], capture_output=True, text=True, timeout=180)
        self.assertIn("diff: 300 frames, no difference", r.stdout, r.stdout + r.stderr)
        share = float(re.search(r"coverage: ([\d.]+)%", r.stdout).group(1))
        self.assertGreater(share, 99.9, r.stdout)


if __name__ == "__main__":
    unittest.main()
