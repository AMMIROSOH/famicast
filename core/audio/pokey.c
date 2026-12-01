// SPDX-License-Identifier: BSD-3-Clause
// Copyright holders: Brad Oliver, Eric Smith, Juergen Buchmueller (MAME).
// Borrow timing, channel stepping and polynomial logic adapted from MAME's
// src/devices/sound/pokey.cpp, including work by the A7800 contributors.

#include "pokey.h"

enum {
    CLOCK_15KHZ = 1, FILTER_2 = 2, FILTER_1 = 4,
    JOIN_34 = 8, JOIN_12 = 16, FAST_3 = 32, FAST_1 = 64, POLY9 = 128,
    VOLUME_ONLY = 16, PURE_TONE = 32, NOISE_4 = 64, BYPASS_POLY5 = 128
};

static void reload(Pokey *chip, unsigned channel) {
    chip->counter[channel] = (uint8_t)~chip->frequency[channel];
    chip->borrow[channel] = 0;
}

static void increment(Pokey *chip, unsigned channel, uint8_t delay) {
    static const uint8_t timer_mask[4] = {1, 2, 0, 4};
    if (++chip->counter[channel] == 0 && !chip->borrow[channel]) {
        chip->borrow[channel] = delay;
        chip->irq_pending |= chip->irq_enable & timer_mask[channel];
    }
}

static void clock_output(Pokey *chip, unsigned channel) {
    unsigned control = chip->control[channel];
    if (!(control & BYPASS_POLY5) && !(chip->poly5 & 1)) return;
    if (control & PURE_TONE) chip->output[channel] ^= 1;
    else if (control & NOISE_4) chip->output[channel] = chip->poly4 & 1;
    else chip->output[channel] = (chip->audctl & POLY9 ? chip->poly9 : chip->poly17) & 1;
}

static void clock_pair(Pokey *chip, unsigned low, int joined) {
    unsigned high = low + 1;
    if (chip->borrow[low] && --chip->borrow[low] == 0) {
        if (joined) increment(chip, high, 1);
        else reload(chip, low);
        clock_output(chip, low);
        if (low == 2) chip->filter[0] = chip->audctl & FILTER_1 ? chip->output[0] : 1;
    }
    if (chip->borrow[high] && --chip->borrow[high] == 0) {
        if (joined) reload(chip, low);
        reload(chip, high);
        clock_output(chip, high);
        if (low == 2) chip->filter[1] = chip->audctl & FILTER_2 ? chip->output[1] : 1;
    }
}

static void clock_counters(Pokey *chip, unsigned ctl) {
    unsigned p4 = chip->poly4, p5 = chip->poly5;
    unsigned p9 = chip->poly9, p17 = chip->poly17;
    chip->poly4 = ((p4 << 1) | (~((p4 >> 2) ^ (p4 >> 3)) & 1)) & 15;
    chip->poly5 = ((p5 << 1) | (~((p5 >> 2) ^ (p5 >> 4)) & 1)) & 31;
    chip->poly9 = (p9 >> 1) | (((p9 ^ (p9 >> 5)) & 1) << 8);
    chip->poly17 = ((p17 >> 1) & 0xff7f) | (((p17 >> 8 ^ p17 >> 13) & 1) << 7) |
                   ((p17 & 1) << 16);

    if (++chip->clock28 == 28) chip->clock28 = 0;
    if (++chip->clock114 == 114) chip->clock114 = 0;
    int base_tick = (ctl & CLOCK_15KHZ ? chip->clock114 : chip->clock28) == 0;
    if (ctl & FAST_1) increment(chip, 0, ctl & JOIN_12 ? 7 : 4);
    else if (base_tick) increment(chip, 0, 1);
    if (ctl & FAST_3) increment(chip, 2, ctl & JOIN_34 ? 7 : 4);
    else if (base_tick) increment(chip, 2, 1);
    if (base_tick && !(ctl & JOIN_12)) increment(chip, 1, 1);
    if (base_tick && !(ctl & JOIN_34)) increment(chip, 3, 1);
}

void pokey_tick(Pokey *chip) {
    unsigned ctl = chip->audctl;
    if (chip->skctl & 3) clock_counters(chip, ctl);
    /* Reset stops the clocks while in-flight borrows continue to propagate. */
    clock_pair(chip, 2, ctl & JOIN_34);
    clock_pair(chip, 0, ctl & JOIN_12);
}

uint8_t pokey_read(const Pokey *chip, unsigned reg) {
    switch (reg & 15) {
    case 10:
        if (!(chip->skctl & 3)) return 255;
        return (uint8_t)(chip->audctl & POLY9 ? chip->poly9 : chip->poly17 >> 8);
    case 14: return (uint8_t)~chip->irq_pending;
    default: return 255;
    }
}

void pokey_write(Pokey *chip, unsigned reg, uint8_t value) {
    reg &= 15;
    if (reg < 8) {
        if (reg & 1) chip->control[reg / 2] = value;
        else chip->frequency[reg / 2] = value;
        return;
    }
    switch (reg) {
    case 8: chip->audctl = value; break;
    case 9:
        for (unsigned channel = 0; channel < 4; ++channel) {
            reload(chip, channel);
            chip->output[channel] = 0;
        }
        chip->filter[0] = chip->filter[1] = 1;
        break;
    case 14:
        chip->irq_enable = value & 7;
        chip->irq_pending &= chip->irq_enable;
        break;
    case 15:
        if (!(chip->skctl & 3) || !(value & 3)) {
            chip->poly4 = chip->poly5 = 1;
            chip->poly9 = 0xff;
            chip->poly17 = 0x1ff7f;
            chip->clock28 = chip->clock114 = 0;
        }
        if (!(value & 3)) chip->irq_enable = chip->irq_pending = 0;
        chip->skctl = value;
        break;
    }
}

unsigned pokey_level(const Pokey *chip) {
    unsigned level = 0;
    for (unsigned channel = 0; channel < 4; ++channel) {
        unsigned control = chip->control[channel];
        unsigned signal = chip->output[channel];
        if (channel < 2) signal ^= chip->filter[channel];
        if (signal || (control & VOLUME_ONLY)) level += control & 15;
    }
    return level;
}

int pokey_irq(const Pokey *chip) {
    return (chip->irq_enable & chip->irq_pending) != 0;
}
