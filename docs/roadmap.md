# Roadmap

Order rule: **build the reference before the thing it checks.** For each
system the interpreter and its test harness come before the recompiler, so
the recompiler is never judged against itself. Each milestone has an exit
test; it is "done" only when that test passes in CI.

| System | Milestones | State |
|---|---|---|
| NES and Famicom Disk System | [M0-M11, speed passes](../systems/nes/docs/roadmap.md) | done (a few test ROMs and boards open) |
| Game Boy and Game Boy Color | [G1-G6](../systems/gb/docs/roadmap.md) | done (timing tests and RAM code open) |
| Sega Genesis / Mega Drive | [C1-C2 (CPUs), D1-D5](../systems/genesis/docs/roadmap.md) | done (public test ROMs and a console recording open) |
| Atari 2600 | [A1-A6](../systems/atari2600/docs/roadmap.md) | done (cartridge schemes, TIA quirks and test ROMs open) |
| Master System / Mark III | [S1-S3](../systems/mastersystem/docs/roadmap.md) | done (public test ROMs open) |
| Game Gear | a mode of the Master System ([S4](../systems/mastersystem/docs/roadmap.md)) | done (stereo open) |
| Capcom Play System I | [P1-P8](../systems/cps1/docs/roadmap.md) | P1-P6 done (zips; the machine, picture and sound; `retrocast`; 210 sets; recompiled) |
| Capcom Play System II | [P1–P6](https://github.com/Viper-Bit/retrocast/issues/67) | P1–P6 done, with SDL gameplay, save states, 323 game sets showing boot progress, and 68000 recompilation. |
| Neo Geo MVS | [P1–P10](https://github.com/Viper-Bit/retrocast/issues/68) | P1–P10 done: the window, save states, 278 of 282 game sets booting, the protected cartridges and 68000 recompilation. |
| Neo Geo AES | [P1–P5](https://github.com/Viper-Bit/retrocast/issues/117) | P1–P5 done: the AES board and BIOS (`mode = aes`), the memory card, 254 of 270 comparable sets matching MAME's `aes` frame for frame, and recompiled and built-in programs on the AES. |
| PC Engine / TurboGrafx-16 | [P1–P9](https://github.com/Viper-Bit/retrocast/issues/69) | P1–P4 done: the HuC6280 interpreter passes SingleStepTests huc6280 (640,000 tests, cycle by cycle); the machine (VDC, VCE, timer, interrupts, pad, the 384 KB and Street Fighter II mappings) compared with MAME at frame 1200 on all 411 HuCards of the No-Intro set: 326 pixel for pixel, 408 at least 95%, all at least 90%; the PSG matches MAME's on its own writes; the recompiler, all 411 in lockstep with the interpreter without a difference. Opt-in (`SYSTEMS=pce`). |
| Window menu | [P1–P5](https://github.com/Viper-Bit/retrocast/issues/128) | P1–P5 done: Esc or Select+Start pauses the game; states, reset, quit and every system's settings in tabs, written to the `.ini` at once, in `retrocast` and recompiled games. |
| Next systems | [Systems roadmap](https://github.com/Viper-Bit/retrocast/issues/76) | PC Engine next |

A new system follows the same steps: CPU templates and interpreter
against independent tests, the system and its test ROMs, the window
program behind `core/frontend/system.h`, then the recompiler and the
lockstep diff. Code moves to `core/` when a second system needs it.
CPUs live in `cpu/<name>/`, one folder per CPU, shared by every system
with that CPU (the list: [cpu/README.md](../cpu/README.md)).

## Later
- **One program for every system: done for playing.** `retrocast` plays a
  game of any system, picked from the file's bytes (`core/detect.h`,
  `--system` to override); it replaced the `nes`, `gb`, `genesis` and
  `atari2600` window programs (one copy of SDL3 instead of four). The
  headless programs stay one per system: SDL-free, and the tests and CI
  run them.
- **One recompiler** (`retrocast-recomp` in place of `nesrecomp`,
  `gbrecomp`, `genesisrecomp`, `atari2600recomp`, `smsrecomp`, `cps1recomp`, `cps2recomp`, `neogeorecomp`, `pcerecomp`): open. The existing tools
  share names (`fnv1a`, `explore`, `emit_program`, `Region`, ...) and the
  6502's templates are unprefixed (`Op`, `OPS`, `body`): each recompiler
  needs its names made static or prefixed, then one `main` picks the
  system as `retrocast` does. They are build-time tools, one per system
  in the release, so this saves little.

## Stretch
- JIT for code in RAM or found at run time. With play-to-recompile and auto
  hints, ROM code is above 99.9% recompiled in the test games and FDS RAM
  code is recompiled per disk file, so a JIT has little left to gain.
- Analysis build: symbols per block for IDA/Ghidra, with a write-up.
- Hand-written x86-64 backend, checked against the C backend with `--diff`.
