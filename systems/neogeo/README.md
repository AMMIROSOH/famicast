# Neo Geo (MVS / AES)

The SNK Neo Geo MVS in [retrocast](../../README.md), built under
[issue #68](https://github.com/Viper-Bit/retrocast/issues/68), and the AES home
console as a mode of it ([issue #117](https://github.com/Viper-Bit/retrocast/issues/117)). Open a named MAME
set ZIP with `retrocast SET.zip`, or run the headless checker with
`neogeo_headless ROM_FOLDER SET FRAMES`.

## Status

- **P1, game table and loader (done)**: 289 sets from MAME 0.289 `snk/neogeo.cpp`,
  including the `neogeo` (MVS) and `aes` BIOS sets and the MV-1/2/4F boards that
  share the MVS BIOS. Each set carries its BIOS options (31 for MVS, 14 for AES)
  and MAME's default.
- **P2, video and the machine (done)**: an MV-1 board with one cartridge slot.
  - **CPUs**: the 12 MHz 68000 and the 4 MHz Z80 (copies of the shared cores with
    the `neogeo_` prefix), the BIOS and cartridge vector switch, P ROM banking above
    1 MiB, and the Z80's four ROM windows.
  - **Interrupts**: vblank, the display position timer with its three reload
    modes, the power-on IRQ3, and the watchdog.
  - **Picture**: 320×224 output. The LSPC draws sprites line by line, with shrink,
    chaining, flips and auto animation, then the fix layer from the BIOS or the
    cartridge. The palette has two banks, shadow, and MAME's resistor levels.
  - **Board**: the Z80 command and reply latches with the NMI gate, the YM2610's
    timers and status, the uPD4990A calendar, and the MVS inputs.
  - **Result**: 184 of the 186 plain cartridges (MAME's `neobase`) reach their
    title and attract screens, and a coin and Start begin a game. The two others
    are `ssideki3`, which runs but only drew a black frame at the sampled time, and
    `mvstemp`, which MAME also marks as not working.
- **P3, the YM2610 (done)**: stereo at 8 MHz / 144 (55,555.6 Hz), mixed as MAME
  mixes the Neo Geo.
  - **FM**: four channels on the OPN core shared with the Genesis (`core/audio/opn.c`).
  - **SSG**: three tone channels, noise and the envelope, clocked in ymfm's order.
  - **ADPCM**: six ADPCM-A channels and the ADPCM-B channel with its nibble
    buffer, repeat and limit, with both end-of-sample flags.
  - **Checked against MAME**: register writes replayed through MAME 0.289's ymfm.
    ADPCM-A, ADPCM-B and the SSG match it sample for sample. FM matches closely,
    but not bit for bit (see the verification log).
- **P4, the protected and encrypted sets (done)**: MAME's cartridge devices
  ported to C (`runtime/cart.c`), chosen by the set's board in the table.
  - **At load**: the CMC42 and CMC50 sprite and fix encryption, the CMC50 Z80
    ROM, NEO-PCM2 sample scrambling, the SMA and PVC program scrambles, the
    kof98 and kof2002-family block shuffles, and the bootlegs' own decoders
    and patches. The set's ROMs are decrypted in place.
  - **On the bus**: the SMA random numbers and banking, the PVC colour
    packing and banking, the kof98 and mslugx ALTERA chips, Fatal Fury 2's
    ALPHA-8921, the bootleg RAM and banks, cartridge RAM for `jockeygp` and
    `vliner`, and fix-layer banking for boards with more than 128 KiB of it.
  - **Result**: all 93 protected and encrypted sets reach their title and
    attract screens.
  - **Not done**: the special inputs of `vliner`, `irrmaze`, `kizuna4p` and the
    mahjong sets.
- **P5, the boot test (done)**: `tools/neogeo_boot.py` runs every game set for
  20 emulated seconds and writes [the compatibility list](docs/compatibility.md).
  With `--mame` it also compares the last frame with MAME's frame of the same
  number (snapshots from `tools/neogeo_mame_snap.lua`, which also records the
  host time MAME's calendar started from; the probe starts ours there).
  - **Result**: 278 of 282 sets boot. Three need chips MAME lists as undumped,
    and `mvstemp` stays black, as MAME marks it not working. 269 of the 278
    last frames match MAME pixel for pixel.
  - **Not matching**: `irrmaze` (MAME's snapshot includes its artwork), the
    five `vliner` sets and `kizuna4p` (their special inputs are not done),
    `pbobbl2n` (two frames ahead after its attract demo starts) and `kof2k4se`.
- **P6, the recompiler (done)**: the shared 68000 recompiler turns a set's fixed
  P ROM (its first MiB, at 0x000000) into C. The interpreter runs the banked P ROM
  at 0x200000 and the BIOS.
  - **Result**: lockstep with the interpreter passed for 3000 frames in 12 sets,
    including SMA, PVC and CMC sets. 61-89% of 68000 clocks ran in generated code.
  - **Speed**: no faster yet. Generated code makes the same bus accesses as the
    interpreter, and the 68000 is about a quarter of the run time.
  - **Not recompiled**: `kof98`, `sbp`, `kof10th` and the `kf2k3bl`/`kf2k3upl`
    bootlegs, whose cartridges change what the 68000 fetches from the fixed ROM.

- **P7, the window (done)**: `retrocast SET.zip` plays a set, with MAME's default
  BIOS. `neogeo.zip` and any parent ZIP must be in the same folder. A ZIP counts as
  Neo Geo when it holds any cartridge chip of a set in the table, by CRC and size;
  `cmake/detect_system.cmake` applies the same rule to `ROMS`. All 283 game ZIPs
  in a full folder are detected, and `neogeo.zip` and `aes.zip` alone are not. The
  backup RAM is kept in `SET.nv` beside the set.
- **P8, save states (done)**: F2 saves the whole machine to `SET.state` beside the
  set, and F4 loads it. A state belongs to its set and to the build that wrote it.
  A state from another set or build, or a damaged file, is refused, and the game
  keeps running. For `kof10th`, the fix layer it writes as it runs is kept too.
- **P9, the build contract (done)**: `-DROMS=SET.zip` builds `NAME`, the
  recompiled window, and `NAME_headless`, like the other systems. With `EMBED_ROM`
  (the default) the window holds the set as it was loaded, BIOS included, and runs
  without the ZIP. Its saves then go beside the program. On quitting, the window
  writes the code the interpreter ran to `NAME.misses`, and the next build
  recompiles that code too. Neo Geo adds no build options of its own.
- **P10, the release (done)**: in the default `SYSTEMS`, so `retrocast` opens Neo
  Geo sets, and `neogeo_headless` and `neogeorecomp` are in the release
  archives. The site lists the sets (`tools/site_data.py neogeo`).
### The AES (#117)

- **P1, the AES board (done)**: `mode = aes` (`NEOGEO_MODE=aes`) runs a set on
  the AES with the AES BIOS from `aes.zip`: no coin slots, calendar, test button,
  watchdog or backup RAM, and the cartridge's own fix layer and Z80 program.
- **P2, the memory card (done)**: 2 KiB, `aes.card` beside the sets for every game.
- **P3, against MAME (done)**: 254 of 270 comparable sets match MAME's `aes`
  driver frame for frame at 20 seconds ([AES compatibility list](docs/compatibility-aes.md)).
  The comparison found the AES joystick's select lines, which the BIOS uses to
  see a joystick.
- **P4, the build contract (done)**: recompiled and built-in programs run on the
  AES; a folder with only `aes.zip` builds for the AES.
- **P5, the release (done)**: in the docs, the release kit's README and the site.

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

## Running

```powershell
cmake -S . -B build/neogeo -DFRONTEND=OFF -DSYSTEMS=neogeo -DTESTS=ON
cmake --build build/neogeo --target neogeo_headless neogeo_machine_test
$env:NEOGEO_FRAME = 'mslug.ppm'
build/neogeo/neogeo_headless '<ROM-FOLDER>' mslug 1200   # 20 emulated seconds
```

The runner prints the final 68000 PC and frame CRC. Set `NEOGEO_FRAME` to a PPM
path for the last frame. Add `NEOGEO_EVERY=N` to also write every Nth frame as
`PATH.NNNNN.ppm`. `NEOGEO_STATE_AT=F` saves a state at frame F and runs on. It
then loads the state, runs the same frames again and fails unless the machine ends
the same. `NEOGEO_COIN=F` inserts a coin at frame F and presses Start one
second later. `NEOGEO_PCM` writes the sound as raw signed 16-bit little-endian
stereo at 55,555.6 Hz. `NEOGEO_YMLOG` records every YM2610 port write, with the
sample it came before, for replaying through another implementation. An optional
fourth argument names a BIOS option.

In the window (`retrocast '<ROM-FOLDER>/mslug.zip'`), the controls are the CPS-2
layout. Z, X, S and A are the A, B, C and D buttons, Enter is Start, and Right
Shift inserts a coin. Gamepads use the same layout. To use another BIOS, set
`bios = unibios40` (a wrong name shows the set's options) in `neogeo.ini` beside
`retrocast`. `default` is MAME's (`euro`).

The real 68000 runs at 12 MHz, and games slow down when a busy scene (Metal
Slug's bosses) needs more than a frame of its time, on the hardware and in MAME.
`cpu_speed = 200` in `neogeo.ini` (`NEOGEO_CPU_SPEED=200` for `neogeo_headless`)
runs it at twice that, from 100 to 400 percent; the video, the Z80 and the sound
keep their speed. The slowdown goes, but a game timed to the CPU may run wrong,
and frames no longer match MAME's.

`mode = aes` in `neogeo.ini` runs the set on the AES home console (#117) instead.
It needs `aes.zip` beside the set and not `neogeo.zip`. `bios` is then an AES
option (`asia`, `japan`, `unibios40`, ...). The AES reports itself as one on the
system port, uses the cartridge's own fix layer and Z80 program (it has no BIOS
for either), and has no coin slots, calendar, backup RAM or watchdog. So there is
no `SET.nv`, and its save states are `SET.aes.state`. Games save to the memory
card, `aes.card` beside the sets: one 2 KiB card for every game, like a player's
card. A new card is blank (unformatted), as one from MAME. `neogeo_headless` takes
`NEOGEO_MODE=aes`, with an AES option as its BIOS argument. `NEOGEO_CARD=PATH`
inserts a card: it's read from PATH if the file exists, and written back at the
end. Without it no card is in, as in MAME. A recompiled window with its set built in
(`EMBED_ROM`) also carries the AES's default BIOS when `aes.zip` was beside the set
at the build, so `mode = aes` works there too, with no ZIP. Its `aes.card` and
states go beside the program. A folder with `aes.zip` and no `neogeo.zip` builds
for the AES only: the build's run is an AES run, and the program then runs with
`mode = aes` (in MVS mode it says so). In AES mode the window title ends in
`(SET - AES)`. The [AES compatibility list](docs/compatibility-aes.md)
compares every set with MAME's `aes` driver (`tools/neogeo_boot.py --aes`). Reset (the frontend's reset
key) resets the 68000 as the board's reset button does.

### Recompiling and lockstep

```powershell
cmake -S . -B build/neogeo -DSYSTEMS=neogeo -DROMS='<ROM-FOLDER>/mslug.zip'
cmake --build build/neogeo --target mslug mslug_headless
build/neogeo/mslug                                              # the window, set built in
$env:NEOGEO_COIN = 1200
build/neogeo/mslug_headless '<ROM-FOLDER>' mslug 3000 --diff
```

A ZIP in `ROMS` is recognized by its chips, as `retrocast` does. The BIOS and any
parent ZIP must be in the same folder. `AUTO_HINTS` first runs the set in the
interpreter for `AUTO_HINTS_FRAMES`, with a coin at frame 1200. It records each
address it ran (`NEOGEO_EXECUTED`). The recompiler starts from those addresses, the
vectors, and the `NAME.misses` the window saved. `EMBED_ROM` writes the loaded set
as C (`NEOGEO_EMBED_OUTPUT`). With it off, run the window with the set's ZIP.
`--diff` runs an interpreter-only machine alongside and compares the two machines
after every frame. It prints how many clocks ran in generated code. Keep the code
images, traces, embedded sets and generated C local.

`neogeo_machine_test` runs a hand-assembled BIOS without ROMs. `ym2610_test`
plays a fixed register program over synthetic ADPCM data and checks its pinned
hash.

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
- [Compatibility list](docs/compatibility.md), [AES compatibility list](docs/compatibility-aes.md)
