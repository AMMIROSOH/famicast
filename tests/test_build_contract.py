"""The build contract (docs/architecture.md, "Adding a system"): systems add
no CMake options or cache variables of their own; every system is driven by
the shared ones below."""
import re
import subprocess
import unittest

SHARED = {"CMAKE_BUILD_TYPE", "FRONTEND", "SDL3_PREFIX", "AUTO_HINTS", "AUTO_HINTS_FRAMES",
          "EMBED_ROM", "ROMS", "FDS_BIOS", "TESTS", "WERROR", "SYSTEMS"}
SETTING = re.compile(r"^\s*(?:option\((\w+)|set\((\w+)\s.*\bCACHE\s+(?!INTERNAL)\w+)", re.M)


def settings(text):
    return {a or b for a, b in SETTING.findall(text)}


class BuildContract(unittest.TestCase):
    def test_only_shared_settings(self):
        files = subprocess.run(["git", "ls-files", "*CMakeLists.txt", "*.cmake"], capture_output=True,
                               text=True, check=True).stdout.split()
        for path in files:
            if path == "cmake/sdl3_options.cmake":  # SDL's own switches, forced
                continue
            with open(path, encoding="utf-8") as f:
                extra = settings(f.read()) - SHARED
            self.assertFalse(extra, "%s adds %s: use SYSTEMS, ROMS and the shared options" % (path, sorted(extra)))

    def test_pattern(self):
        self.assertEqual(settings('option(CPS2_HEADLESS "x" OFF)\nset(X 1 CACHE STRING "")\n'
                                  'set(D ${d} CACHE INTERNAL "")\n'), {"CPS2_HEADLESS", "X"})


if __name__ == "__main__":
    unittest.main()
