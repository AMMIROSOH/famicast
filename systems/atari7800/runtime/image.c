#include "image.h"
#include <string.h>

/* The v4 audio field encodes one of five supported chip placements. */
static int configure_pokey(A78PokeyConfig *config, unsigned audio, unsigned interrupts) {
    static const uint16_t primary[] = {0, 0, 0x450, 0x450, 0x800, 0x4000};
    if (audio >= sizeof primary / sizeof primary[0]) return -1;
    config->base[0] = primary[audio];
    config->base[1] = audio == 1 || audio == 3 ? 0x440 : 0;
    unsigned wired = (config->base[0] ? 1u : 0u) | (config->base[1] ? 2u : 0u);
    if (interrupts & ~wired) return -1;
    config->irq_mask = (uint8_t)interrupts;
    return 0;
}

static int legacy_pokey(A78PokeyConfig *config, unsigned flags) {
    switch (flags) {
    case 0: return configure_pokey(config, 0, 0);
    case 0x400: return configure_pokey(config, 1, 0);
    case 0x040: return configure_pokey(config, 2, 0);
    case 0x440: return configure_pokey(config, 3, 0);
    case 0x8000: return configure_pokey(config, 4, 0);
    case 1: return configure_pokey(config, 5, 0);
    default: return -1;
    }
}

int a78_image_parse(A78Image *out, const uint8_t *image, size_t size) {
    const uint8_t *rom = image;
    A78CartType type = A78_LINEAR;
    int pal = 0;
    A78PokeyConfig pokey = {0};
    if (size >= 128 && !memcmp(image + 1, "ATARI7800", 9)) {
        uint32_t declared = ((uint32_t)image[49] << 24) | ((uint32_t)image[50] << 16) |
                            ((uint32_t)image[51] << 8) | image[52];
        unsigned mapper = ((unsigned)image[53] << 8) | image[54];
        int unsupported;
        if (image[0] >= 4) {
            /* V4 mapper and expansion fields take precedence over the legacy field. */
            mapper = image[64];
            unsupported = mapper > 1 || image[65] || image[66] || image[68] ||
                          configure_pokey(&pokey, image[67], image[69]);
            type = mapper == 1 ? A78_SUPERGAME : A78_LINEAR;
        } else {
            unsupported = legacy_pokey(&pokey, mapper & ~2u) != 0;
            type = mapper & 2 ? A78_SUPERGAME : A78_LINEAR;
        }
        if (declared != size - 128 || unsupported) {
            return -1;
        }
        rom += 128;
        size -= 128;
        pal = image[57] & 1;
    }
    A78Cart cart;
    if (a78_cart_init(&cart, rom, size, type)) return -1;
    *out = (A78Image){rom, size, type, pal, pokey};
    return 0;
}
