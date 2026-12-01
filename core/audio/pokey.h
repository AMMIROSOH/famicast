#ifndef RETROCAST_POKEY_H
#define RETROCAST_POKEY_H

#include <stdint.h>

typedef struct {
    uint8_t frequency[4], control[4], counter[4], borrow[4], output[4];
    uint8_t filter[2];
    uint8_t audctl, skctl, irq_enable, irq_pending;
    unsigned clock28, clock114;
    unsigned poly4, poly5, poly9, poly17;
} Pokey;

void pokey_tick(Pokey *chip);
uint8_t pokey_read(const Pokey *chip, unsigned reg);
void pokey_write(Pokey *chip, unsigned reg, uint8_t value);
unsigned pokey_level(const Pokey *chip);
int pokey_irq(const Pokey *chip);
#endif
