# Atari 7800 verification log

## P2 POKEY

- MSVC Release with warnings as errors passed the cartridge, machine and POKEY CTest suites.
- The POKEY suite checks the exact output level after STIMER, channel polarity, the high-pass latch and completion of an in-flight borrow during SKCTL reset.
- The initial headless checks used 17 synthetic A78 cases covering legacy and v4 placement, dual-chip audio, mirrors, PAL and rejected headers.
- A synthetic cartridge produced a 779 Hz tone in Retrocast and MAME. This checks pitch for one tone.
- For Food Fight and Ninja Golf, 240 frames per title were byte-identical to the P1 Retrocast captures. Against the stored MAME captures, 164 of 240 Food Fight frames and 154 of 240 Ninja Golf frames matched.

SKCTL two-tone mode, paddle inputs, the keyboard and serial I/O remain pending. Real POKEY cartridges and physical hardware remain unverified.
