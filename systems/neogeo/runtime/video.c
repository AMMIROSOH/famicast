/* The LSPC: video RAM, sprites, the fix layer and the palette, after MAME
 * 0.289 neogeo_spr.cpp (the regular, undecoded renderer) and neogeo_v.cpp. */
#include "machine.h"

#include <string.h>

enum { HBEND = 28, MAX_SPRITES_PER_LINE = 96, MAX_SPRITES = 381 };

/* Horizontal shrink: which of the 16 pixels are drawn (bit 15 first). */
static const uint16_t zoom_x_tables[16] = {
    0x0080, 0x0880, 0x0888, 0x2888, 0x288a, 0x2a8a, 0x2aaa, 0xaaaa,
    0xaaea, 0xbaea, 0xbaeb, 0xbbeb, 0xbbef, 0xfbef, 0xfbff, 0xffff,
};

/* The 5-bit DAC (3900, 2200, 1000, 470 and 220 ohms) with the dark bit's
 * 8200 ohm pulldown and the shadow's 150 ohm one, as MAME's resnet weights. */
static uint8_t level(unsigned value, double pulldown)
{
    static const double ohms[5] = {3900, 2200, 1000, 470, 220};
    double total = pulldown ? 1 / pulldown : 0, sum = 0;
    for (int i = 0; i < 5; ++i) {
        total += 1 / ohms[i];
        if (value >> i & 1)
            sum += 1 / ohms[i];
    }
    return (uint8_t)(255 * sum / total + 0.5);  /* all bits without a pulldown is 255 */
}

void neogeo_palette_write(NeoMachine *s, unsigned index, uint16_t v)
{
    static const double pulldown[4] = {0, 8200, 150, 1 / (1 / 8200.0 + 1 / 150.0)};
    s->palette[index] = v;
    unsigned dark = v >> 15;
    unsigned r = (v >> 14 & 1) | (v >> 7 & 0x1e);
    unsigned g = (v >> 13 & 1) | (v >> 3 & 0x1e);
    unsigned b = (v >> 12 & 1) | (v << 1 & 0x1e);
    for (unsigned shadow = 0; shadow < 2; ++shadow) {
        double p = pulldown[dark + 2 * shadow];
        s->pens[index + 0x2000 * shadow] =
            (uint32_t)level(r, p) << 16 | (uint32_t)level(g, p) << 8 | level(b, p);
    }
}

void neogeo_vram_write(NeoMachine *s, unsigned reg, uint16_t v)
{
    switch (reg) {
    case 0:
        s->vram_offset = v & 0x8000 ? v & 0x87ff : v;
        break;
    case 1:
        s->vram[s->vram_offset] = v;
        /* A15 is not part of the increment */
        s->vram_offset = (s->vram_offset & 0x8000) | ((s->vram_offset + s->vram_modulo) & 0x7fff);
        if (s->vram_offset & 0x8000)
            s->vram_offset &= 0x87ff;
        break;
    case 2:
        s->vram_modulo = v;
        return;
    }
    s->vram_buffer = s->vram[s->vram_offset];
}

static int on_line(unsigned line, unsigned y, unsigned rows)
{
    return rows == 0 || rows >= 0x20 || ((line - y) & 0x1ff) < rows * 0x10;
}

void neogeo_parse_sprites(NeoMachine *s, unsigned line)
{
    uint16_t *list = &s->vram[line & 1 ? 0x8680 : 0x8600];
    unsigned y = 0, rows = 0, count = 0;
    for (unsigned n = 0; n < MAX_SPRITES && count < MAX_SPRITES_PER_LINE; ++n) {
        uint16_t control = s->vram[0x8200 | n];
        if (!(control & 0x40)) {
            y = 0x200 - (control >> 7);
            rows = control & 0x3f;
        }
        if (rows && on_line(line, y, rows))
            list[count++] = (uint16_t)n;
    }
    /* the rest of the list is 0, with one extra entry */
    memset(list + count, 0, (MAX_SPRITES_PER_LINE - count + 1) * sizeof(*list));
}

/* One sprite pixel from the C ROMs as loaded (C1 and C2 bytes interleaved). */
static unsigned sprite_pixel(const NeoMachine *s, uint32_t address)
{
    address &= s->sprite_mask;
    uint32_t at = ((address & ~0xffu) >> 1) | (((address & 8) ^ 8) << 3) | ((address & 0xf0) >> 2);
    if ((size_t)at + 3 >= s->sprite_size)
        return 0;
    const uint8_t *p = s->sprites + at;
    unsigned x = address & 7;
    return (p[3] >> x & 1) << 3 | (p[1] >> x & 1) << 2 | (p[2] >> x & 1) << 1 | (p[0] >> x & 1);
}

static void draw_sprites(NeoMachine *s, unsigned line, uint16_t *pixels)
{
    const uint16_t *list = &s->vram[line & 1 ? 0x8680 : 0x8600];
    int last = MAX_SPRITES_PER_LINE - 1;
    while (last >= 0 && !list[last])
        --last;
    if (last != MAX_SPRITES_PER_LINE - 1)
        ++last;  /* a 0 at the end may be a real sprite 0 */
    unsigned y = 0, x = 0, rows = 0, zoom_y = 0, zoom_x = 0;
    for (int i = 0; i <= last; ++i) {
        unsigned n = list[i] & 0x1ff;
        uint16_t control = s->vram[0x8200 | n], zoom = s->vram[0x8000 | n];
        if (control & 0x40) {  /* chained: the next column */
            x = (x + zoom_x + 1) & 0x1ff;
            zoom_x = zoom >> 8 & 15;
        } else {
            y = 0x200 - (control >> 7);
            x = s->vram[0x8400 | n] >> 7;
            zoom_y = zoom & 0xff;
            zoom_x = zoom >> 8 & 15;
            rows = control & 0x3f;
        }
        if (x >= 0x140 && x <= 0x1f0)
            continue;
        if (!on_line(line, y, rows))
            continue;
        unsigned sprite_line = (line - y) & 0x1ff, zoom_line = sprite_line & 0xff;
        int invert = sprite_line >> 8 & 1;
        if (invert)
            zoom_line ^= 0xff;
        if (rows > 0x20) {
            zoom_line %= (zoom_y + 1) << 1;
            if (zoom_line > zoom_y) {
                zoom_line = ((zoom_y + 1) << 1) - 1 - zoom_line;
                invert = !invert;
            }
        }
        uint8_t entry = s->zoom[zoom_y << 8 | zoom_line];
        unsigned sprite_y = entry & 15, tile = entry >> 4;
        if (invert) {
            sprite_y ^= 15;
            tile ^= 0x1f;
        }
        unsigned at = n << 6 | tile << 1;
        uint16_t attr = s->vram[at + 1];
        uint32_t code = ((uint32_t)attr << 12 & 0xf0000) | s->vram[at];
        if (!s->anim_disabled) {
            if (attr & 8)
                code = (code & ~7u) | (s->anim_counter & 7);
            else if (attr & 4)
                code = (code & ~3u) | (s->anim_counter & 3);
        }
        if (attr & 2)
            sprite_y ^= 15;
        uint16_t table = zoom_x_tables[zoom_x];
        uint32_t address = code << 8 | sprite_y << 4;
        int step = 1;
        if (attr & 1) {
            address += 15;
            step = -1;
        }
        unsigned pens = (attr >> 8) << 4;
        /* x past 0x1f0 starts left of the screen and wraps to 0 */
        int column = x <= 0x1f0 ? (int)x : (int)x - 0x200;
        for (int p = 0; p < 16 && table; ++p, table <<= 1, address += step) {
            if (!(table & 0x8000))
                continue;
            unsigned pixel = sprite_pixel(s, address);
            if (pixel && column >= 0 && column < NEOGEO_WIDTH)
                pixels[column] = (uint16_t)(pens | pixel);
            ++column;
        }
    }
}

static void draw_fix(NeoMachine *s, unsigned line, uint16_t *pixels)
{
    int cart = s->aes || s->latch >> 5 & 1;  /* the AES has no fix-layer BIOS */
    const uint8_t *gfx = cart ? s->fix : s->fix_bios;
    size_t size = cart ? s->fix_size : s->fix_bios_size;
    if (!gfx || !size)
        return;
    static const unsigned offsets[4] = {0x10, 0x18, 0x00, 0x08};
    /* Cartridges with more than 128 KiB of fix layer pick a bank per row (MAME's
     * FIX_BANKTYPE_GAROU) or per row and column group (FIX_BANKTYPE_KOF2000). */
    unsigned bank_type = cart && size > 0x20000 ? s->cart.fix_bank : 0, row = line >> 3;
    int garou[34] = {0};
    if (bank_type == 1) {
        int bank = 0;
        for (unsigned y = 0, k = 0; y < 32; k += 2) {
            if (s->vram[0x7500 + k] == 0x0200 && (s->vram[0x7580 + k] & 0xff00) == 0xff00) {
                bank = s->vram[0x7580 + k] & 3;
                garou[y++] = bank;
            }
            garou[y++] = bank;
        }
    }
    for (unsigned x = 0; x < 40; ++x) {
        uint16_t entry = s->vram[0x7000 | (line >> 3) | x << 5];
        uint32_t code = entry & 0x0fff;
        if (bank_type == 1)
            code += 0x1000u * (unsigned)(garou[(row - 2) & 31] ^ 3);
        else if (bank_type == 2)
            code += 0x1000u * (((s->vram[0x7500 + ((row - 1) & 31) + 32 * (x / 6)] >> (5 - x % 6) * 2) & 3) ^ 3);
        uint32_t base = code << 5 | (line & 7);
        unsigned pens = (entry >> 12) << 4;
        for (unsigned i = 0; i < 4; ++i) {
            uint8_t data = gfx[(base + offsets[i]) % size];
            if (data & 0x0f)
                pixels[x * 8 + i * 2] = (uint16_t)(pens | (data & 0x0f));
            if (data & 0xf0)
                pixels[x * 8 + i * 2 + 1] = (uint16_t)(pens | data >> 4);
        }
    }
}

void neogeo_draw_line(NeoMachine *s, unsigned line)
{
    if (line < 16 || line >= 16 + NEOGEO_HEIGHT)
        return;
    uint16_t pixels[NEOGEO_WIDTH];
    for (unsigned x = 0; x < NEOGEO_WIDTH; ++x)
        pixels[x] = 0xfff;
    draw_sprites(s, line, pixels);
    draw_fix(s, line, pixels);
    const uint32_t *pens = s->pens + (s->latch >> 7 & 1) * 0x1000 + (s->latch & 1) * 0x2000;
    uint32_t *out = s->frame + (line - 16) * NEOGEO_WIDTH;
    for (unsigned x = 0; x < NEOGEO_WIDTH; ++x)
        out[x] = pens[pixels[x]];
}
