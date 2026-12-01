#ifndef ATARI7800_IMAGE_H
#define ATARI7800_IMAGE_H

#include "machine.h"

enum { A78_IMAGE_CAPACITY = 4 * 1024 * 1024 + 128 };
typedef struct {
    const uint8_t *rom;
    size_t size;
    A78CartType type;
    int pal;
    A78PokeyConfig pokey;
} A78Image;

int a78_image_parse(A78Image *out, const uint8_t *image, size_t size);
#endif
