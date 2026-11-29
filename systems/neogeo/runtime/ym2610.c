/* The YM2610 (ym2610.h). */
#include "ym2610.h"

#include <string.h>

enum { B_STEP_MIN = 127, B_STEP_MAX = 24576 };

static int clamp(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }

void ym2610_reset(Ym2610 *y, const uint8_t *rom_a, size_t rom_a_size,
                  const uint8_t *rom_b, size_t rom_b_size)
{
    memset(y, 0, sizeof(*y));
    opn_reset(&y->fm);
    for (int c = 0; c < 6; ++c)
        y->adpcm_a_regs[0x08 + c] = 0xdf;
    y->adpcm_b_regs[0x0c] = y->adpcm_b_regs[0x0d] = 0xff;
    y->noise_state = 1;
    y->flag_mask = 0xbf;
    y->b_step = B_STEP_MIN;
    y->b_status = 0x02;  /* BRDY */
    y->b_address = 0xffffffffu;
    y->rom_a = rom_a;
    y->rom_a_size = rom_a_size;
    y->rom_b = rom_b;
    y->rom_b_size = rom_b_size;
}

int ym2610_irq(const Ym2610 *y) { return (y->fm.status & 3) != 0; }

uint8_t ym2610_read(Ym2610 *y, unsigned port)
{
    switch (port & 3) {
    case 0:
        return y->fm.status & 3;  /* shortcut: never busy; upgrade if a driver waits on it */
    case 1:
        return y->address < 0x0e ? y->ssg[y->address] : y->address < 0x10 ? 0xff : 0;
    case 2:
        return (uint8_t)((y->eos | (y->b_status & 1) << 7) & y->flag_mask);
    default:
        return 0;
    }
}

/* ---- ADPCM-A ---- */

static uint32_t a_reg16(const Ym2610 *y, unsigned low, int c)
{
    return (uint32_t)y->adpcm_a_regs[low + c] | (uint32_t)y->adpcm_a_regs[low + 8 + c] << 8;
}

static void adpcm_a_write(Ym2610 *y, unsigned reg, uint8_t v)
{
    y->adpcm_a_regs[reg] = v;
    if (reg)
        return;
    for (int c = 0; c < 6; ++c) {
        if (!(v >> c & 1))
            continue;
        Ym2610AdpcmA *a = &y->adpcm_a[c];
        a->playing = !(v & 0x80);
        if (a->playing) {
            a->address = a_reg16(y, 0x10, c) << 8;
            a->nibble = a->byte = a->step = 0;
            a->accumulator = 0;
        }
    }
}

static void adpcm_a_clock(Ym2610 *y, int c)
{
    static const uint16_t steps[49] = {
        16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45, 50, 55, 60, 66, 73, 80, 88, 97,
        107, 118, 130, 143, 157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449,
        494, 544, 598, 658, 724, 796, 876, 963, 1060, 1166, 1282, 1411, 1552,
    };
    static const int8_t step_inc[8] = {-1, -1, -1, -1, 2, 5, 7, 9};
    Ym2610AdpcmA *a = &y->adpcm_a[c];
    if (!a->playing) {
        a->accumulator = 0;
        return;
    }
    unsigned data;
    if (!a->nibble) {
        uint32_t end = (a_reg16(y, 0x20, c) + 1) << 8;
        if (((a->address ^ end) & 0xfffff) == 0) {  /* the chip compares 20 bits */
            a->playing = 0;
            a->accumulator = 0;
            y->eos |= (uint8_t)(1 << c);
            return;
        }
        a->byte = a->address < y->rom_a_size ? y->rom_a[a->address] : 0;
        ++a->address;
        data = a->byte >> 4;
        a->nibble = 1;
    } else {
        data = a->byte & 15u;
        a->nibble = 0;
    }
    int delta = (2 * (int)(data & 7) + 1) * steps[a->step] / 8;
    if (data & 8)
        delta = -delta;
    a->accumulator = (int16_t)((a->accumulator + delta) & 0xfff);
    a->step = (uint8_t)clamp(a->step + step_inc[data & 7], 0, 48);
}

static void adpcm_a_output(const Ym2610 *y, int c, int32_t out[2])
{
    unsigned control = y->adpcm_a_regs[0x08 + c];
    int vol = (int)((control & 0x1f) ^ 0x1f) + (int)((y->adpcm_a_regs[1] & 0x3f) ^ 0x3f);
    if (vol >= 63)
        return;
    int mul = 15 - (vol & 7), shift = 4 + 1 + (vol >> 3);
    int value = (((int16_t)(y->adpcm_a[c].accumulator << 4)) * mul >> shift) & ~3;
    if (control & 0x80) out[0] += value;
    if (control & 0x40) out[1] += value;
}

/* ---- ADPCM-B: ymfm's channel with external ROM, never recording ---- */

enum { B_EOS = 0x01, B_BRDY = 0x02, B_PLAYING = 0x04, B_DRAIN = 0x08, B_INTERNAL_PLAYING = 0x10,
       B_SUPPRESS_WRITE = 0x20, B_LATCH = 0xffffffffu };

static unsigned b_reg16(const Ym2610 *y, unsigned low)
{
    return y->adpcm_b_regs[low] | (unsigned)y->adpcm_b_regs[low + 1] << 8;
}

static void b_set(Ym2610 *y, unsigned set, unsigned reset)
{
    y->b_status = (uint8_t)((y->b_status & ~reset) | set);
}

static uint32_t b_consume(Ym2610 *y, unsigned count)
{
    uint32_t result = y->b_buffer >> (32 - 4 * count);
    y->b_buffer <<= 4 * count;
    y->b_nibbles = (uint8_t)(y->b_nibbles > count ? y->b_nibbles - count : 0);
    return result;
}

/* The next ROM byte into the buffer; 1 when it was the last of the end unit. */
static int b_request(Ym2610 *y)
{
    if (y->b_address == B_LATCH)
        y->b_address = (uint32_t)b_reg16(y, 2) << 8;
    uint8_t data = y->b_address < y->rom_b_size ? y->rom_b[y->b_address] : 0;
    y->b_buffer |= (uint32_t)data << (24 - 4 * y->b_nibbles);
    y->b_nibbles += 2;
    if ((y->b_address & 0xff) == 0xff) {  /* the last byte of a 256-byte unit */
        uint32_t unit = y->b_address >> 8;
        if (unit == b_reg16(y, 4))
            return 1;
        if (unit == b_reg16(y, 12)) {  /* the limit wraps to 0 without a flag */
            y->b_address = 0;
            return 0;
        }
    }
    y->b_address = (y->b_address + 1) & 0xffffff;
    return 0;
}

static void adpcm_b_write(Ym2610 *y, unsigned reg, uint8_t v)
{
    if (reg == 0)
        v = (uint8_t)((v | 0x20) & ~0x40);  /* external memory, never recording */
    y->adpcm_b_regs[reg] = v;
    if (reg != 0)
        return;
    if (v & 1) {
        b_set(y, B_BRDY | (y->b_status & B_INTERNAL_PLAYING ? B_EOS : 0), B_INTERNAL_PLAYING);
        return;
    }
    b_set(y, B_BRDY, B_PLAYING | B_DRAIN | B_INTERNAL_PLAYING | B_SUPPRESS_WRITE);
    y->b_address = B_LATCH;
    if (v & 0x80) {
        y->b_buffer = 0;
        y->b_nibbles = 0;
        y->b_position = 0;
        y->b_accumulator = y->b_output = 0;
        y->b_step = B_STEP_MIN;
        b_set(y, B_PLAYING | B_INTERNAL_PLAYING, B_EOS);
    }
}

static void adpcm_b_clock(Ym2610 *y)
{
    if (!(y->adpcm_b_regs[0] & 0x80) || !(y->b_status & B_INTERNAL_PLAYING)) {
        y->b_prev_output = y->b_output;
        y->b_position = 0;
        b_set(y, 0, B_INTERNAL_PLAYING);
        return;
    }
    uint32_t position = y->b_position + b_reg16(y, 9);
    y->b_position = (uint16_t)position;
    if (position < 0x10000)
        return;
    int repeat = y->adpcm_b_regs[0] >> 4 & 1;
    if (y->b_nibbles) {
        unsigned data = b_consume(y, 1);
        static const uint8_t scale[8] = {57, 57, 57, 57, 77, 102, 128, 153};
        int delta = (2 * (int)(data & 7) + 1) * y->b_step / 8;
        if (data & 8)
            delta = -delta;
        y->b_accumulator = clamp(y->b_accumulator + delta, -32768, 32767);
        y->b_step = clamp(y->b_step * scale[data & 7] / 64, B_STEP_MIN, B_STEP_MAX);
        y->b_prev_output = y->b_output;
        y->b_output = y->b_accumulator;
        if (!y->b_nibbles) {
            y->b_accumulator = 0;
            y->b_step = B_STEP_MIN;
            b_set(y, B_EOS, 0);
            if (!repeat)
                b_set(y, 0, B_INTERNAL_PLAYING);
        }
    }
    if ((y->b_status & B_INTERNAL_PLAYING) && y->b_nibbles < 3 && b_request(y)) {
        b_consume(y, 3);
        if (repeat)
            y->b_address = (uint32_t)b_reg16(y, 2) << 8;
    }
}

static void adpcm_b_output(const Ym2610 *y, int32_t out[2])
{
    int32_t pos = y->b_position;
    int32_t result = (y->b_prev_output * ((pos ^ 0xffff) + 1) + y->b_output * pos) >> 16;
    result = result * y->adpcm_b_regs[11] >> 9;
    if (y->adpcm_b_regs[1] & 0x80) out[0] += result;
    if (y->adpcm_b_regs[1] & 0x40) out[1] += result;
}

/* ---- the SSG: an AY-3-8910 clocked at 8 MHz / 32 ---- */

static void ssg_clock(Ym2610 *y)
{
    for (int c = 0; c < 3; ++c) {
        unsigned period = y->ssg[2 * c] | (y->ssg[2 * c + 1] & 15u) << 8;
        if (++y->tone_count[c] >= period) {
            y->tone_state[c] ^= 1;
            y->tone_count[c] = 0;
        }
    }
    ++y->noise_count;
    if ((unsigned)(y->noise_count >> 1) >= (y->ssg[6] & 31u) && y->noise_count != 1) {
        y->noise_state ^= ((y->noise_state & 1) ^ (y->noise_state >> 3 & 1)) << 17;
        y->noise_state >>= 1;
        y->noise_count = 0;
    }
    if (++y->envelope_count >= (unsigned)(y->ssg[11] | y->ssg[12] << 8)) {
        ++y->envelope_state;
        y->envelope_count = 0;
    }
}

static int ssg_output(Ym2610 *y)
{
    static const int16_t amplitudes[32] = {
        0, 32, 78, 141, 178, 222, 262, 306, 369, 441, 509, 585, 701, 836, 965, 1112,
        1334, 1595, 1853, 2146, 2576, 3081, 3576, 4135, 5000, 6006, 7023, 8155, 9963, 11976, 14132, 16382,
    };
    unsigned shape = y->ssg[13], hold = shape & 1, alternate = shape >> 1 & 1;
    unsigned attack = shape >> 2 & 1, cont = shape >> 3 & 1, envelope;
    if ((hold | (cont ^ 1)) && y->envelope_state >= 32) {
        y->envelope_state = 32;
        envelope = ((attack ^ alternate) & cont) ? 31 : 0;
    } else {
        if (alternate)
            attack ^= y->envelope_state >> 5 & 1;
        envelope = (y->envelope_state & 31u) ^ (attack ? 0 : 31);
    }
    int sum = 0;
    for (int c = 0; c < 3; ++c) {
        unsigned noise = (y->ssg[7] >> (3 + c) & 1) | (y->noise_state & 1);
        unsigned tone = (y->ssg[7] >> c & 1) | y->tone_state[c];
        unsigned volume = 0;
        if (noise & tone) {
            if (y->ssg[8 + c] & 0x10) {
                volume = envelope;
            } else {
                volume = (y->ssg[8 + c] & 15u) * 2;
                if (volume)
                    volume |= 1;
            }
        }
        sum += amplitudes[volume];
    }
    return sum;
}

/* ---- the chip ---- */

void ym2610_write(Ym2610 *y, unsigned port, uint8_t v)
{
    switch (port & 3) {
    case 0:
        y->address = v;
        return;
    case 2:
        y->address = 0x100 | v;
        return;
    case 1:
        if (y->address & 0x100)
            return;
        if (y->address < 0x0e) {
            y->ssg[y->address] = v;
            if (y->address == 0x0d)
                y->envelope_state = 0;
        } else if (y->address >= 0x10 && y->address < 0x1c) {
            adpcm_b_write(y, y->address & 15u, v);
        } else if (y->address == 0x1c) {
            y->flag_mask = (uint8_t)(~v & 0xbf);
            y->eos &= (uint8_t)~(v & 0x3f);
            if (v & 0x80)
                y->b_status &= (uint8_t)~1;  /* ADPCM-B end of sample */
        } else if (y->address >= 0x20) {
            opn_write(&y->fm, 0, y->address, v);
        }
        return;
    case 3:
        if (!(y->address & 0x100))
            return;
        if (y->address < 0x130)
            adpcm_a_write(y, y->address & 0x3fu, v);
        else
            opn_write(&y->fm, 1, y->address & 0xff, v);
        return;
    }
}

void ym2610_sample_parts(Ym2610 *y, int32_t mix[2], int *ssg_out)
{
    int fm[6];
    opn_sample(&y->fm, fm, 32767);
    if (++y->sample_phase == 3) {
        y->sample_phase = 0;
        for (int c = 0; c < 6; ++c)
            adpcm_a_clock(y, c);
    }
    adpcm_b_clock(y);
    mix[0] = mix[1] = 0;
    static const int channels[4] = {1, 2, 4, 5};  /* the OPN's channels 1 and 4 are not there */
    for (int i = 0; i < 4; ++i) {
        int c = channels[i], v = fm[c] >> 1;
        if (y->fm.ch[c].pan & 2) mix[0] += v;
        if (y->fm.ch[c].pan & 1) mix[1] += v;
    }
    for (int c = 0; c < 6; ++c)
        adpcm_a_output(y, c, mix);
    adpcm_b_output(y, mix);

    /* 4.5 SSG clocks a sample, as ymfm's 2:9 resampler: an even sample takes
     * four clocks at weight 2 and a fifth at 1, an odd one the last output at 1
     * and four clocks at 2. The order decides on which side of a period write
     * a tone flips, so it is ymfm's. */
    int ssg = 0;
    if (y->ssg_clocks & 1)
        ssg += y->ssg_last;
    for (int i = 0; i < 4; ++i) {
        ssg_clock(y);
        ssg += 2 * (y->ssg_last = ssg_output(y));
    }
    if (!(y->ssg_clocks & 1)) {
        ssg_clock(y);
        ssg += y->ssg_last = ssg_output(y);
    }
    ++y->ssg_clocks;
    *ssg_out = ssg * 2 / (3 * 9);
}

void ym2610_sample(Ym2610 *y, int16_t out[2])
{
    int32_t mix[2];
    int ssg;
    ym2610_sample_parts(y, mix, &ssg);
    for (int k = 0; k < 2; ++k)
        out[k] = (int16_t)clamp((int)(clamp(mix[k], -32768, 32767) * 0.98 + ssg * 0.84), -32768, 32767);
}
