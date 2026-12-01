#include "pokey.h"
#include <stdio.h>

#define CHECK(condition) do { if (!(condition)) { \
    fprintf(stderr, "line %d: %s\n", __LINE__, #condition); return 1; \
} } while (0)

int main(void) {
    Pokey chip = {0};
    CHECK(pokey_read(&chip, 10) == 255);
    pokey_write(&chip, 15, 3);
    pokey_write(&chip, 0, 2);
    pokey_write(&chip, 1, 0xaf);
    pokey_write(&chip, 8, 0x40);
    pokey_write(&chip, 14, 1);
    pokey_write(&chip, 9, 0);
    CHECK(pokey_level(&chip) == 15);
    for (int i = 0; i < 5; ++i) pokey_tick(&chip);
    CHECK(pokey_level(&chip) == 15);
    pokey_tick(&chip);
    CHECK(pokey_level(&chip) == 0);
    CHECK(pokey_irq(&chip));
    CHECK((pokey_read(&chip, 14) & 1) == 0);
    pokey_write(&chip, 14, 0);
    CHECK(!pokey_irq(&chip));
    CHECK(pokey_read(&chip, 14) == 255);
    pokey_write(&chip, 1, 0x17);
    CHECK(pokey_level(&chip) == 7);
    for (int i = 0; i < 50; ++i) pokey_tick(&chip);
    CHECK(pokey_level(&chip) == 7);
    CHECK(pokey_read(&chip, 10) != 255);
    pokey_write(&chip, 15, 0);
    CHECK(pokey_read(&chip, 10) == 255);
    /* A joined fast pair clocks the upper channel on a 16-bit borrow. */
    chip = (Pokey){0};
    pokey_write(&chip, 15, 3);
    pokey_write(&chip, 0, 2);
    pokey_write(&chip, 2, 1);
    pokey_write(&chip, 3, 0xa9);
    pokey_write(&chip, 8, 0x50);
    pokey_write(&chip, 9, 0);
    for (int i = 0; i < 264; ++i) pokey_tick(&chip);
    CHECK(pokey_level(&chip) == 9);
    pokey_tick(&chip);
    CHECK(pokey_level(&chip) == 0);

    /* The shared 15 kHz prescaler clocks independent low-speed channels. */
    chip = (Pokey){0};
    pokey_write(&chip, 15, 3);
    pokey_write(&chip, 7, 0xa5);
    pokey_write(&chip, 8, 1);
    pokey_write(&chip, 9, 0);
    for (int i = 0; i < 113; ++i) pokey_tick(&chip);
    CHECK(pokey_level(&chip) == 0);
    pokey_tick(&chip);
    CHECK(pokey_level(&chip) == 5);
    /* Channel 3 samples channel 1 when the high-pass filter is enabled. */
    chip = (Pokey){0};
    pokey_write(&chip, 15, 3);
    pokey_write(&chip, 0, 30);
    pokey_write(&chip, 1, 0xaf);
    pokey_write(&chip, 8, 0x44);
    pokey_write(&chip, 9, 0);
    for (int i = 0; i < 27; ++i) pokey_tick(&chip);
    CHECK(pokey_level(&chip) == 15);
    pokey_tick(&chip);
    CHECK(pokey_level(&chip) == 0);

    /* SKCTL reset freezes the counters but lets an in-flight borrow finish. */
    chip = (Pokey){0};
    pokey_write(&chip, 15, 3);
    pokey_write(&chip, 1, 0xaf);
    pokey_write(&chip, 8, 0x40);
    pokey_write(&chip, 9, 0);
    pokey_tick(&chip);
    pokey_write(&chip, 15, 0);
    for (int i = 0; i < 2; ++i) pokey_tick(&chip);
    CHECK(pokey_level(&chip) == 15);
    pokey_tick(&chip);
    CHECK(pokey_level(&chip) == 0);
    for (int i = 0; i < 28; ++i) pokey_tick(&chip);
    CHECK(pokey_level(&chip) == 0);
    return 0;
}
