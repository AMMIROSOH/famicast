"""Report Neo Geo archive coverage against the compiled table, with the BIOS options."""

import argparse
from collections import Counter
from pathlib import Path

from cps2_rom_audit import audit, read_table

TABLE = Path(__file__).resolve().parents[1] / "systems/neogeo/runtime/games.c"
BIOS_SETS = ("neogeo", "aes")


def bios_report(games, locations, name):
    """Options of a BIOS set whose chips are all found in its own ZIP."""
    game = games[name]
    have = [option for index, option in enumerate(game["bios"], 1)
            if all(key and name in locations[key] for _, _, key in game["bios_chips"][index])]
    return have, game["bios"][game["bios_default"] - 1]


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("folder", type=Path, help="directory containing MAME ZIPs")
    cli.add_argument("--set", action="append", dest="selected", help="report a specific set (repeatable)")
    cli.add_argument("--verify", action="store_true", help="read matching members and check CRC-32")
    args = cli.parse_args()
    if not args.folder.is_dir():
        cli.error(f"not a directory: {args.folder}")
    games = read_table(TABLE, "neogeo")
    selected = args.selected or list(games)
    if unknown := set(selected) - games.keys():
        cli.error(f"unknown set: {', '.join(sorted(unknown))}")
    results, locations, errors = audit(games, args.folder, sorted(set(selected) | set(BIOS_SETS)),
                                       args.verify, extra=())
    print(f"Neo Geo ({'verified bytes' if args.verify else 'ZIP metadata'}): {args.folder}")
    counts = Counter(results[name][0] for name in selected)
    print(", ".join(f"{counts[status]} {status}" for status in ("complete", "incomplete", "absent")))
    for name in BIOS_SETS:
        have, default = bios_report(games, locations, name)
        state = "default present" if default in have else f"default {default} missing"
        print(f"{name}.zip BIOS: {len(have)}/{len(games[name]['bios'])} options, {state}"
              + (f" ({', '.join(have)})" if have else ""))
    known = {name.lower() for name in games}
    if strays := sorted(p.stem for p in args.folder.glob("*.zip") if p.stem.lower() not in known):
        print("Not MAME Neo Geo sets: " + ", ".join(strays))
    for error in errors:
        print(f"Unreadable: {error}")
    for name in selected:
        status, missing = results[name]
        if args.selected or status == "incomplete":
            print(f"{name}: {status} - {games[name]['title']}")
            for chip in missing:
                print(f"  {chip}")
    if absent := [name for name in selected if results[name][0] == "absent"]:
        print("Absent sets: " + ", ".join(absent))
    return bool(errors or (args.selected and any(results[name][0] != "complete" for name in selected)))


if __name__ == "__main__":
    raise SystemExit(main())
