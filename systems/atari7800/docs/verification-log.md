# Atari 7800 verification log

## P2 POKEY

- MSVC Release with warnings as errors passed the cartridge, machine and POKEY CTest suites.
- The POKEY suite checks the exact output level after STIMER, channel polarity, the high-pass latch and completion of an in-flight borrow during SKCTL reset.
- The initial headless checks used 17 synthetic A78 cases covering legacy and v4 placement, dual-chip audio, mirrors, PAL and rejected headers.
- A synthetic cartridge produced a 779 Hz tone in Retrocast and MAME. This checks pitch for one tone.
- For Food Fight and Ninja Golf, 240 frames per title were byte-identical to the P1 Retrocast captures. Against the stored MAME captures, 164 of 240 Food Fight frames and 154 of 240 Ninja Golf frames matched.

SKCTL two-tone mode, paddle inputs, the keyboard and serial I/O remain pending. Real POKEY cartridges and physical hardware remain unverified.

## P4 6502 recompiler

```sh
cmake -S . -B build-a78 -DSYSTEMS=atari7800 -DFRONTEND=OFF -DROMS=/path/game.a78
cmake --build build-a78 --target game_headless
build-a78/game_headless --embedded --bios BIOS --frames 240 --diff
```

Omit `--bios` for direct cartridge boot. With `EMBED_ROM=OFF`, pass the
matching ROM path in place of `--embedded`. `AUTO_HINTS` traces direct
cartridge boot. To trace a real BIOS session, use `atari7800_headless ROM
--bios BIOS --frames 240 --trace build-a78/game.trace` before configuring. Name the trace after the
game target.

The headless recompiler covers native 7800 mode. Blocks in the SuperGame
window stop when their bank changes, and cartridge dispatch takes the
BIOS overlay into account. The randomized CTest cartridge verifies the
two bank writes, mid-block POKEY timer IRQs and at least 70% compiled
CPU cycle coverage. The shared trace format and lockstep
checks are described in the
[Atari 5200 verification log](../../atari5200/docs/verification-log.md).

Food Fight and Ninja Golf each passed lockstep for 2,400 frames with the
real BIOS.
