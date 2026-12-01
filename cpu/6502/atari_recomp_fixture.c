/* Synthetic ROMs for the headless trace -> C -> lockstep tests. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

static int write_image(const char *path, const uint8_t *bytes, size_t size) {
    FILE *file = fopen(path, "wb");
    if (!file) return 1;
    int failed = fwrite(bytes, 1, size, file) != size;
    if (fclose(file)) failed = 1;
    return failed;
}

int main(int argc, char **argv) {
    if (argc != 3 && argc != 4) return 2;
    uint8_t base;
    if (!strcmp(argv[1], "atari5200") && argc == 4) base = 0x80;
    else if (!strcmp(argv[1], "atari7800") && argc == 3) base = 0xf0;
    else return 2;

    uint8_t rom[4096] = {
        0xa9, 0xea, 0x85, 0x80, /* Install NOP at $0080. */
        0xa9, 0x60, 0x85, 0x81, /* Install RTS at $0081. */
        0x20, 0x80, 0x00,       /* JSR $0080. */
        0xa9, 0xe8, 0x85, 0x80, /* Change NOP to INX at the same PC. */
        0x20, 0x80, 0x00,
        0xf8, 0x18, 0xa9, 0x09, 0x69, 0x01, 0xd8, /* NMOS decimal ADC. */
        0x4c, 0x00, base
    };
    for (unsigned i = sizeof rom - 5; i < sizeof rom; i += 2) rom[i] = base;
    if (write_image(argv[2], rom, sizeof rom)) return 1;
    if (argc == 4) {
        uint8_t bios[2048] = {0x4c, 0x00, base};
        for (unsigned i = sizeof bios - 5; i < sizeof bios; i += 2) bios[i] = 0xf8;
        if (write_image(argv[3], bios, sizeof bios)) return 1;
    }
    return 0;
}
