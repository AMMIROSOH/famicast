"""Generate the CPS-2 compiled C game table from a pinned MAME cps2.cpp."""

from pathlib import Path

from mame_table import generate, main, render  # noqa: F401  (re-exported for callers)

TABLE = Path(__file__).resolve().parents[1] / "systems" / "cps2" / "runtime" / "games.c"

if __name__ == "__main__":
    main("cps2", "cps2.cpp", TABLE)
