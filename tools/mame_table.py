"""Generate a compiled C ROM-set table (core/romset.h) from a pinned MAME driver source."""

import argparse
import csv
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
LOADS = {"ROM_LOAD": "LINEAR", "ROM_LOAD16_BYTE": "BYTE16", "ROM_LOAD16_WORD_SWAP": "SWAP16",
         "ROM_LOAD32_BYTE": "BYTE32", "ROM_LOAD32_WORD_SWAP": "SWAP32",
         "ROM_LOAD64_BYTE": "BYTE64", "ROM_LOAD64_WORD": "WORD64"}
# ROMX_LOAD flag sets (without ROM_BIOS) and the wiring they mean.
ROMX = {frozenset(): "LINEAR", frozenset({"ROM_SKIP(1)"}): "BYTE16",
        frozenset({"ROM_GROUPWORD", "ROM_REVERSE"}): "SWAP16",
        frozenset({"ROM_SKIP(3)"}): "BYTE32",
        frozenset({"ROM_GROUPWORD", "ROM_REVERSE", "ROM_SKIP(2)"}): "SWAP32",
        frozenset({"ROM_SKIP(7)"}): "BYTE64", frozenset({"ROM_GROUPWORD", "ROM_SKIP(6)"}): "WORD64"}


def strip_comments(source):
    return re.sub(r'"(?:\\.|[^"\\])*"|/\*.*?\*/|//[^\n]*',
                  lambda m: m.group(0) if m.group(0).startswith('"') else " ", source, flags=re.S)


def split_args(text):
    args, depth, quoted, start = [], 0, False, 0
    for i, ch in enumerate(text):
        if ch == '"' and (i == 0 or text[i - 1] != "\\"):
            quoted = not quoted
        elif not quoted and ch in "([":
            depth += 1
        elif not quoted and ch in ")]":
            depth -= 1
        elif not quoted and not depth and ch == ",":
            args.append(text[start:i].strip())
            start = i + 1
    args.append(text[start:].strip())
    return args


def read_macros(source):
    """Function-like and object-like #defines whose bodies hold ROM statements."""
    macros = {}
    for name, params, body in re.findall(r"^#define\s+(\w+)(\([^)]*\))?[ \t]*((?:.*\\\n)*.*)$", source, re.M):
        body = body.replace("\\\n", " ")
        if "ROM_" in body or "NEO" in body:
            macros[name] = ([p.strip() for p in params[1:-1].split(",")] if params else None, body)
    return macros


def statements(text, macros, depth=0):
    """Yield (op, args) with macros expanded."""
    if depth > 16:
        raise ValueError("macro expansion too deep")
    i = 0
    while True:
        match = re.compile(r"\s*(\w+)\s*").match(text, i)
        if not match:
            if text[i:].strip():
                raise ValueError(f"unrecognized ROM text: {text[i:i + 60].strip()}")
            return
        name, i = match.group(1), match.end()
        args = None
        if i < len(text) and text[i] == "(":
            level, start = 0, i
            for j in range(i, len(text)):
                level += {"(": 1, ")": -1}.get(text[j], 0) if text[j] in "()" else 0
                if not level:
                    break
            args, i = text[start + 1:j], j + 1
        params, body = macros.get(name, (None, None))
        if body is not None and (params is None) == (args is None):
            if params:
                values = split_args(args)
                if len(values) != len(params):
                    raise ValueError(f"{name}: expected {len(params)} arguments")
                body = re.sub(r"\b(" + "|".join(map(re.escape, params)) + r")\b",
                              lambda m: values[params.index(m.group(1))], body)
            yield from statements(body, macros, depth + 1)
        elif args is None:
            raise ValueError(f"unrecognized ROM statement: {name}")
        else:
            yield name, split_args(args)


def number(value, sizes):
    value = sizes.get(value, value)
    if not re.fullmatch(r"[\dA-Fa-fxX+\-*() ]+", value):
        raise ValueError(f"not a number: {value}")
    return int(eval(re.sub(r"\b0+(\d)", r"\1", value), {"__builtins__": {}}))  # digits and + - * only


def parse_set(name, block, macros, sizes):
    num = lambda value: number(value, sizes)
    regions, bios = {}, {}
    entries = chip = None
    default = None
    for op, args in statements(block, macros):
        if op in ("ROM_REGION", "ROM_REGION16_BE", "ROM_REGION16_LE", "ROM_REGION32_BE"):
            length, region, flags = args
            flags = {flag.strip() for flag in flags.split("|")} - {"0", "ROMREGION_BE", "ROMREGION_16BIT"}
            if flags - {"ROMREGION_ERASEFF", "ROMREGION_ERASE00"}:
                raise ValueError(f"{name}: unsupported region flags {flags}")
            region = json.loads(region)
            if region in regions:
                raise ValueError(f"{name}: duplicate region {region}")
            entries = []
            regions[region] = {"size": num(length), "erase": 255 if "ROMREGION_ERASEFF" in flags else 0,
                               "entries": entries}
            chip = None
        elif op in LOADS or op == "ROMX_LOAD":
            filename, offset, length, hashes, *flags = args
            mode, option = LOADS.get(op), 0
            if op == "ROMX_LOAD":
                (flags,) = flags
                found = {flag.strip() for flag in flags.split("|")}
                for flag in list(found):
                    if (m := re.fullmatch(r"ROM_BIOS\((.+)\)", flag)):
                        option = num(m.group(1)) + 1
                        found.discard(flag)
                if frozenset(found) not in ROMX:
                    raise ValueError(f"{name}: unsupported ROMX_LOAD flags {flags}")
                mode = ROMX[frozenset(found)]
            checksums = re.fullmatch(r"(BAD_DUMP\s+)?CRC\(([0-9A-Fa-f]{8})\)\s+SHA1\s*\(([0-9A-Fa-f]{40})\)(\s+BAD_DUMP)?",
                                     hashes)
            if not checksums and hashes != "NO_DUMP":
                raise ValueError(f"{name}: unsupported chip hashes {hashes}")
            chip = {"mode": mode, "name": json.loads(filename), "size": num(length), "bios": option,
                    "parts": [{"offset": num(offset), "size": num(length)}]}
            if checksums:
                bad, crc, sha1, bad_after = checksums.groups()
                chip.update(crc=crc.lower(), sha1=sha1.lower())
                if bad or bad_after:
                    chip["bad_dump"] = True
            entries.append(chip)
        elif op == "ROM_CONTINUE" and chip is not None:
            offset, length = map(num, args)
            chip["parts"].append({"offset": offset, "size": length})
            chip["size"] += length
        elif op == "ROM_IGNORE" and chip is not None:
            length, = map(num, args)
            chip["parts"].append({"ignore": length})
            chip["size"] += length
        elif op == "ROM_RELOAD" and chip is not None:
            offset, length = map(num, args)
            chip = {**chip, "parts": [{"offset": offset, "size": length}]}
            entries.append(chip)
        elif op == "ROM_FILL" and entries is not None:
            offset, length, value = map(num, args)
            entries.append({"fill": value, "offset": offset, "size": length})
            chip = None
        elif op == "ROM_COPY" and entries is not None:
            source, source_offset, offset, length = args
            entries.append({"copy": json.loads(source), "source": num(source_offset),
                            "offset": num(offset), "size": num(length)})
            chip = None
        elif op == "ROM_SYSTEM_BIOS":
            index, option, _ = args
            bios[num(index)] = json.loads(option)
        elif op == "ROM_DEFAULT_BIOS":
            default = json.loads(args[0])
        else:
            raise ValueError(f"{name}: unsupported ROM operation {op}")
    options = [bios[i] for i in sorted(bios)]
    if options != [bios.get(i) for i in range(len(bios))]:
        raise ValueError(f"{name}: BIOS options are not numbered from 0")
    if default is not None and default not in options:
        raise ValueError(f"{name}: unknown default BIOS {default}")
    return {"regions": regions, "bios": options,
            "bios_default": options.index(default) + 1 if default else 1 if options else 0}


def generate(source, tag):
    source = strip_comments(source)
    sizes = dict(re.findall(r"^#define\s+(\w+_SIZE)\s+(0x[\dA-Fa-f]+)\b", source, re.M))
    macros = read_macros(source)
    layouts = {}
    for name, block in re.findall(r"^ROM_START\(\s*(\w+)\s*\)(.*?)^ROM_END\b", source, re.M | re.S):
        if name in layouts:
            raise ValueError(f"{name}: duplicate ROM_START")
        layouts[name] = parse_set(name, block, macros, sizes)
    for alias, target in re.findall(r"^#define\s+rom_(\w+)\s+rom_(\w+)\s*$", source, re.M):
        layouts[alias] = layouts[target]

    games = {}
    for kind, row in re.findall(r"^(GAME|CONS)\(\s*(.*?)\)\s*$", source, re.M):
        fields = [x.strip() for x in next(csv.reader([row], skipinitialspace=True, escapechar="\\"))]
        if kind == "GAME":
            year, name, parent, machine, inputs, _, init, rotation, maker, title, flags = fields
        else:
            year, name, parent, _, machine, inputs, _, init, maker, title, flags = fields
            rotation = "ROT0"
        if name in games:
            raise ValueError(f"duplicate GAME {name}")
        games[name] = {"year": year, "parent": None if parent == "0" else parent, "machine": machine,
                       "inputs": inputs, "init": init, "rotation": rotation, "manufacturer": maker,
                       "title": title, "flags": flags, **layouts.get(name, {})}
    if not games or games.keys() != layouts.keys():
        raise ValueError("GAME and ROM_START sets disagree: " +
                         ", ".join(sorted(games.keys() ^ layouts.keys())))
    for name, game in games.items():
        parents = {name}
        while game["parent"]:
            parent = game["parent"]
            if parent in parents:
                raise ValueError(f"{name}: invalid parent chain at {parent}")
            parents.add(parent)
            if parent not in games:  # a parent may belong to another MAME driver
                break
            game = games[parent]
    return {"mame": tag, "games": games}


def render(manifest, prefix, driver):
    lines = [f"/* Generated from MAME {manifest['mame']} {driver}. */",
             '#include "roms.h"', "", "#define N(a) (sizeof(a) / sizeof((a)[0]))"]
    quote = lambda value: json.dumps(value, ensure_ascii=False) if value is not None else "NULL"
    shared = {}  # identical arrays (the BIOS regions of every Neo Geo set) are emitted once

    def emit(kind, ident, rows):
        body = "\n".join(rows)
        if body not in shared:
            shared[body] = ident
            lines.extend([f"static const {kind} {ident}[] = {{", body, "};"])
        return shared[body]

    for name, game in manifest["games"].items():
        arrays = {}
        for tag, region in game["regions"].items():
            rows = []
            for entry in region["entries"]:
                if "fill" in entry:
                    rows.append(f'    {{NULL, {entry["fill"]}, 0, 0, {entry["offset"]}, {entry["size"]}, ROM_FILL, 0}},')
                    continue
                if "copy" in entry:
                    rows.append(f'    {{{quote(entry["copy"])}, 0, 0, {entry["source"]}, {entry["offset"]}, '
                                f'{entry["size"]}, ROM_COPY, 0}},')
                    continue
                source = 0
                for part in entry["parts"]:
                    if "ignore" in part:
                        source += part["ignore"]
                        continue
                    mode = entry["mode"] if "crc" in entry else "UNDUMPED"
                    values = [quote(entry["name"]), "0x" + entry.get("crc", "0"),
                              entry["size"], source, part["offset"], part["size"], "ROM_" + mode]
                    values.append(entry["bios"])
                    rows.append("    {" + ", ".join(map(str, values)) + "},")
                    source += part["size"]
            if rows:
                arrays[tag] = emit("RomLoad", f"chips_{name}_{re.sub(r'[^0-9A-Za-z]', '_', tag)}", rows)
        rows = []
        for tag, region in game["regions"].items():
            array = f"{arrays[tag]}, N({arrays[tag]})" if tag in arrays else "NULL, 0"
            rows.append(f'    {{{quote(tag)}, {region["size"]}, {region["erase"]}, {array}}},')
        game["array"] = emit("RomRegion", f"regions_{name}", rows)
        if game["bios"]:
            game["bios_array"] = emit("char *const", f"bios_{name}",
                                      [f"    {quote(option)}," for option in game["bios"]])
    lines.append(f"const RomGame {prefix}_games[] = {{")
    for name, game in manifest["games"].items():
        fields = (name, *(game[key] for key in ("parent", "machine", "inputs", "init", "rotation", "title")))
        row = "    {" + ", ".join(map(quote, fields)) + f", {game['array']}, N({game['array']})"
        row += (f", {game['bios_array']}, {len(game['bios'])}, {game['bios_default']}"
                if game["bios"] else ", NULL, 0, 0")
        lines.append(row + "},")
    lines.extend(["};", f"const size_t {prefix}_game_count = N({prefix}_games);", ""])
    return "\n".join(lines)


def main(prefix=None, driver=None, table=None):
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("source", type=Path, help=f"MAME {driver or 'driver'} source")
    cli.add_argument("tag", help="MAME release tag, such as mame0289")
    if prefix is None:
        cli.add_argument("prefix", help="C array prefix, such as cps2")
    cli.add_argument("--out", type=Path, default=table)
    args = cli.parse_args()
    if args.out is None:
        cli.error("--out is required")
    manifest = generate(args.source.read_text(encoding="utf-8"), args.tag)
    text = render(manifest, prefix or args.prefix, driver or args.source.name)
    args.out.write_text(text, encoding="utf-8", newline="\n")


if __name__ == "__main__":
    main()
