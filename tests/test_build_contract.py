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

    def test_one_window(self):
        """Every window program (retrocast and each recompiled game) is made by
        frontend_window() in the root CMakeLists.txt, so all get the same
        frontend: the menu, its font and the settings tables (#128)."""
        files = subprocess.run(["git", "ls-files", "*CMakeLists.txt", "*.cmake"], capture_output=True,
                               text=True, check=True).stdout.split()
        for path in files:
            with open(path, encoding="utf-8") as f:
                text = re.sub(r"#.*", "", f.read())  # comments may name them
            for source in ("core/frontend/sdl3_main.c", "core/frontend/menu.c", "menu_font.c"):
                if path != "CMakeLists.txt":
                    self.assertNotIn(source, text, "%s builds a window of its own: use frontend()" % path)
        with open("CMakeLists.txt", encoding="utf-8") as f:
            root = f.read()
        window = root[root.index("function(frontend_window"):root.index("endfunction()", root.index("function(frontend_window"))]
        for source in ("core/frontend/sdl3_main.c", "core/frontend/menu.c", "${GEN_DIR}/menu_font.c"):
            self.assertIn(source, window)

    def test_rom_paths_quoted(self):
        """Every command of a <sys>_recompile() is VERBATIM: without it a ROM
        path with parentheses, as in "(USA)", breaks Makefile builds (#140)."""
        files = subprocess.run(["git", "ls-files", "systems/*/CMakeLists.txt"], capture_output=True,
                               text=True, check=True).stdout.split()
        found = 0
        for path in files:
            with open(path, encoding="utf-8") as f:
                text = re.sub(r"#.*", "", f.read())
            for name, body in re.findall(r"^function\((\w+_recompile)\b(.*?)^endfunction", text, re.M | re.S):
                for command in body.split("add_custom_command(")[1:]:
                    found += 1
                    self.assertRegex(command, r"\bVERBATIM\b", "%s: a command of %s is not VERBATIM" % (path, name))
        self.assertGreaterEqual(found, 16)  # a trace and a recompile in each of 8 systems

    def test_pattern(self):
        self.assertEqual(settings('option(CPS2_HEADLESS "x" OFF)\nset(X 1 CACHE STRING "")\n'
                                  'set(D ${d} CACHE INTERNAL "")\n'), {"CPS2_HEADLESS", "X"})


if __name__ == "__main__":
    unittest.main()
