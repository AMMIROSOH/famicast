/* The YM2610 (OPNB), after MAME 0.289's ymfm (ymfm_opn.cpp ym2610,
 * ymfm_ssg.cpp, ymfm_adpcm.cpp): four FM channels (core/audio/opn.c), the
 * three-channel SSG, six ADPCM-A channels and one ADPCM-B channel. One sample
 * every 144 clocks of its 8 MHz: 72 Z80 T-states, 55,555.6 a second. */
#ifndef NEOGEO_YM2610_H
#define NEOGEO_YM2610_H

#include <stddef.h>
#include <stdint.h>

#include "opn.h"

enum { YM2610_SAMPLE_TSTATES = 72 };

typedef struct {
    uint8_t playing, nibble, byte, step;
    uint32_t address;
    int16_t accumulator;        /* 12 bits */
} Ym2610AdpcmA;

typedef struct {
    Opn fm;
    uint16_t address;           /* bit 8: the upper address port */
    uint8_t ssg[16];
    uint16_t tone_count[3];
    uint8_t tone_state[3], envelope_state, noise_count;
    uint16_t envelope_count;
    uint32_t noise_state, ssg_clocks;  /* ssg_clocks: samples made, for the 2:9 order */
    int ssg_last;               /* the SSG's last output, three channels summed */
    uint8_t adpcm_a_regs[0x30];
    Ym2610AdpcmA adpcm_a[6];
    uint8_t adpcm_b_regs[0x10];
    uint8_t b_status, b_nibbles;  /* status: ymfm's EOS, BRDY, PLAYING and internal bits */
    uint32_t b_buffer, b_address;  /* buffered nibbles, left-justified; ~0 until latched */
    uint16_t b_position;
    int32_t b_accumulator, b_step, b_output, b_prev_output;
    uint8_t eos, flag_mask;
    uint8_t sample_phase;       /* ADPCM-A runs every third sample */
    const uint8_t *rom_a, *rom_b;
    size_t rom_a_size, rom_b_size;
} Ym2610;

/* rom_b may equal rom_a: sets without their own ADPCM-B ROM share them. */
void ym2610_reset(Ym2610 *y, const uint8_t *rom_a, size_t rom_a_size,
                  const uint8_t *rom_b, size_t rom_b_size);
uint8_t ym2610_read(Ym2610 *y, unsigned port);
void ym2610_write(Ym2610 *y, unsigned port, uint8_t v);
/* One sample, stereo, scaled as MAME mixes the Neo Geo (FM and ADPCM at 0.98,
 * the SSG to both sides at 0.84), full scale 32767. */
void ym2610_sample(Ym2610 *y, int16_t out[2]);
/* The same sample before the mix: FM and ADPCM per side (ymfm's outputs 0
 * and 1, before their clamp), and the SSG's three channels mixed to one. */
void ym2610_sample_parts(Ym2610 *y, int32_t mix[2], int *ssg);
int ym2610_irq(const Ym2610 *y);

#endif
