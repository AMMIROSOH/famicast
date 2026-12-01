# Atari 5200 P3 verification

## Running the headless machine

Configure with `-DSYSTEMS=atari5200 -DFRONTEND=OFF -DTESTS=ON` and build
`atari5200_headless` and `atari5200_machine_tests`. The headless runner takes
an external 2 KiB BIOS, a cartridge, a positive frame count and an optional
output path.

```text
atari5200_headless 5200-bios.bin game.a52 120 capture.raw
ctest --test-dir build --output-on-failure --no-tests=error -R ^atari5200_
```

A capture stores one byte per pixel in row order, 384 by 240 pixels per frame.
Each byte is a GTIA hue/luminance code. Use `-C Release` with CTest on
multi-config builds configured and built in Release.

Raw 4, 8, 16, 32 and 40 KiB cartridges are supported. Known two-chip 16 KiB
dumps are identified by CRC. Other raw 16 KiB dumps default to the linear
layout, and raw 40 KiB dumps default to the Bounty Bob layout with the fixed
bank last. A checksummed CART header can select either 16 KiB or 40 KiB wiring
explicitly, or select a 64–512 KiB Super Cart.

## Reference comparisons

- The shared 6502 passed the Nintendulator nestest trace and the independent
  NMOS SingleStepTests for decimal arithmetic and bus accesses.
- The Atari 5200 machine tests check BIOS reset, cartridge reads and writes,
  mapper selection, playfield DMA, JMP, VBLANK NMI, WSYNC, POKEY mapping and
  GTIA collision and priority behavior. The Atari 7800 tests also passed.
- A generated BIOS exercises ANTIC mode E and a GTIA player without using
  commercial firmware. Against MAME 0.289, 15 of 15 steady-state frames matched
  pixel for pixel in the shared 335 × 232 capture region. Reproduce with
  `python systems/atari5200/tests/compare_mame.py MAME ATARI5200_HEADLESS`.
  MAME emits an expected BIOS checksum warning for this fixture.
- The original four-port BIOS (CRC `4248d3e3`) booted Pac-Man, Centipede,
  Galaxian and Bounty Bob Strikes Back! for 1,200 frames each with no CPU jam.
  A 236-frame steady-state sample from Pac-Man matched MAME in the common region
  after normalizing the unused low bit of ordinary GTIA colors. The samples
  from Centipede, Galaxian and Bounty Bob had pixel differences. The last two
  titles also carry partial or unsupported flags in the reference software list.

After the P3 review fixes, all four cartridges booted again for 1,200 frames.
The synthetic comparison remained 15/15, and Pac-Man remained 236/236 after
color normalization. The other three titles each had 0/236 matching frames
in this sample. Machine regressions exercise mode 3 descenders, replay of
bitmap DMA data, high-resolution playfield collisions, GTIA special modes
over text, vertical scroll wrap and blank termination, and DMA on CPU writes.

The machine groups DMA and renders by scanline. Mid-scanline GTIA register
changes, precise DMA contention, and retail frame parity remain open. POKEY
timer interrupts and sound generation reuse the common core. Analog controller
and keypad behavior are pending.

## P4 6502 recompiler

Record a profile with the headless interpreter and rebuild with that profile.
The same game and BIOS inputs are passed to the recompiled executable.

```sh
cmake -S . -B build-a52 -DSYSTEMS=atari5200 -DFRONTEND=OFF
cmake --build build-a52 --target atari5200_headless
build-a52/atari5200_headless BIOS ROM 240 --trace build-a52/atari5200.trace
cmake -S . -B build-a52
cmake --build build-a52 --target atari5200_headless
build-a52/atari5200_headless BIOS ROM 240 --diff
```

The generated C selects a translated instruction using its PC and the opcode
fetched through the live machine bus. Operands and dummy accesses still go
through that bus. Interrupt entry and instructions absent from the profile
use the interpreter. This also handles a PC whose opcode changes after a bank
switch or a write to RAM.

`--diff` compares CPU state after each instruction and machine state at frame
boundaries. It reports the executed recompiled-instruction count and fails if
the run did not execute any generated code. The CTest fixture traces and
recompiles a synthetic program that changes an opcode in RAM and uses decimal
ADC. It includes a synthetic BIOS boot.

The P4 synthetic comparison matched MAME on all 15 steady-state frames while
running generated code. Pac-Man, Centipede, Galaxian and Bounty Bob Strikes
Back! each ran for 1,200 frames under `--diff` and reproduced their existing
Retrocast frame captures byte for byte. The retail MAME results above still
apply.

## References

- [Altirra Hardware Reference Manual](https://www.atari800xl.eu/docs/reference/altirra-hardware-reference-manual.pdf)
  for ANTIC display lists and timing, GTIA priority and graphics latches.
- [MAME Atari driver](https://github.com/mamedev/mame/blob/mame0289/src/mame/atari/atari400.cpp)
  for the CPU map and BIOS placement.
- [MAME Atari 5200 software list](https://github.com/mamedev/mame/blob/mame0289/hash/a5200.xml)
  for known two-chip cartridge CRCs and the reference comparison.
- [Atari800 cartridge definitions](https://github.com/atari800/atari800/blob/master/src/cartridge_info.h)
  and [mapper behavior](https://github.com/atari800/atari800/blob/master/src/cartridge.c)
  for CART type IDs, bank addresses and layout.

## Review notes (#138)

Independent static scenes (a display list and noise data in the cartridge)
were compared with MAME 0.289 on the shared 335 x 232 region. Modes 2-15 at
normal width, player DMA in both resolutions, and priorities 1, 2, 4, 8 and
`$11` in modes 4 and E match pixel for pixel. The 39 two-chip CRCs are exactly
those of MAME's software list.

Open against MAME:

- Vertical scrolling with `VSCROL` at or above the mode's height, or a region
  ended by a blank instruction. The four-bit row counter follows Altirra;
  MAME's picture differs, and neither was checked on hardware.
- Playfield collisions over lit high-resolution pixels (modes 2, 3 and F):
  MAME reports all four playfields, this machine only PF2, as the hardware is
  documented to do. Over unlit pixels both report none.
- Scrolled playfields at normal width sit 4 pixels from MAME's, which looks
  like MAME's error. Scrolled narrow edges, priority 0 with overlapping
  colors, priority `$21` (players over each other), priorities 2 and 4 in
  modes 2 and F, and GTIA modes `$80` and `$C0` in mode F also differ and are
  not settled. MAME does not apply GTIA modes to modes 2 and 3.
- CPU time: MAME 0.289 charges almost no playfield DMA, so it is no reference
  for it.

Missing tests, found by breaking the code on purpose: GTIA modes staying off
the modes that are not high-resolution, a JMP that ends a vertical scroll
region (its address is fetched on every line), and blank rows 8-9 in modes 2
and 3.
