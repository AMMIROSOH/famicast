# Neo Geo (MVS / AES)

The SNK Neo Geo in [retrocast](../../README.md), in progress under
[issue #68](https://github.com/Viper-Bit/retrocast/issues/68). It is not in the
default `SYSTEMS` list or the release yet.

## Status

- **P1, game table and loader (done)**: 289 sets from MAME 0.289 `snk/neogeo.cpp`,
  including the `neogeo` (MVS) and `aes` BIOS sets and the MV-1/2/4F boards that
  share the MVS BIOS. Each set carries its BIOS options (31 for MVS, 14 for AES)
  and MAME's default.
- **P2–P6**: video and the machine, the YM2610, the encrypted and protected sets,
  the boot test, and the recompiler. Not started.

## Loading a set

The shared loader (`core/romset.c`, also used by CPS-2) reads `SET.zip`, then
each parent's ZIP, ending with `neogeo.zip` for the BIOS, the Z80 BIOS (`sm1.sm1`),
the fix-layer BIOS (`sfix.sfix`) and the zoom table (`000-lo.lo`). Chips are
matched by size and CRC, so member names do not matter. Missing chips and chips
MAME lists as undumped are reported with their set and region.

```powershell
cmake -S . -B build/neogeo -DFRONTEND=OFF -DSYSTEMS=neogeo -DTESTS=ON
cmake --build build/neogeo --target neogeo_rom_check romset_test
build/neogeo/neogeo_rom_check '<ROM-FOLDER>' mslug            # MAME's default BIOS
build/neogeo/neogeo_rom_check '<ROM-FOLDER>' mslug unibios40  # a named BIOS option
```

It prints each region's size and CRC.

## Auditing a folder

```powershell
python tools/neogeo_rom_audit.py '<ROM-FOLDER>' [--verify] [--set mslug ...]
```

The audit reads the compiled table, like the CPS-1 and CPS-2 audits. It needs
no MAME executable. It counts complete, incomplete and absent sets, lists each
incomplete set's missing chips and where else they were found, reports which BIOS
options `neogeo.zip` and `aes.zip` hold, and names ZIPs that are not MAME Neo Geo
sets. A set counts as complete when its own chips and its default BIOS option are
present. `--verify` reads every matching member to check its CRC.

Regenerate the table from a MAME release with
`python tools/neogeo_table.py path/to/neogeo.cpp mame0289`. The generator
(`tools/mame_table.py`) is shared with CPS-2. It expands the driver's own
`#define` macros, so a change to `NEO_BIOS_AUDIO_*` or `NEOGEO_BIOS` in MAME
does not need a code change here.

## Docs

- [Verification log](docs/verification-log.md)
