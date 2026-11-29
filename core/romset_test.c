/* romset_test: the wirings, fills, copies and BIOS options of core/romset.c,
 * against chips stored in an in-memory ZIP; exit 1 on any failure. */
#include "romset.h"

#include <stdio.h>
#include <string.h>

static uint8_t data[256];
static ZipEntry entries[2];

/* A stored member: a bare local header, then the bytes. */
static void add(int i, size_t at, const uint8_t *bytes, uint32_t size)
{
    memset(data + at, 0, 30);
    memcpy(data + at, "PK\3\4", 4);
    memcpy(data + at + 30, bytes, size);
    entries[i] = (ZipEntry){.crc = zip_crc32(bytes, size), .size = size, .csize = size,
                            .header = (uint32_t)at};
}

static int failures;
static void expect(const char *what, const uint8_t *got, const char *want, size_t n)
{
    if (memcmp(got, want, n)) {
        printf("FAIL %s:", what);
        for (size_t i = 0; i < n; ++i)
            printf(" %02x", got[i]);
        printf("\n");
        ++failures;
    }
}

int main(void)
{
    const uint8_t a[4] = {1, 2, 3, 4}, b[4] = {5, 6, 7, 8};
    add(0, 0, a, 4);
    add(1, 64, b, 4);
    Zip zip = {data, sizeof data, 2, entries};
    uint32_t ca = entries[0].crc, cb = entries[1].crc;
    const RomLoad wide[] = {
        {"a", ca, 4, 0, 0, 4, ROM_BYTE32, 0},
        {"b", cb, 4, 0, 2, 4, ROM_SWAP32, 0},
    };
    const RomLoad patched[] = {
        {"a", ca, 4, 2, 0, 2, ROM_LINEAR, 0},         /* a source offset, as after ROM_IGNORE */
        {NULL, 0xee, 0, 0, 2, 2, ROM_FILL, 0},
        {"wide", 0, 0, 1, 4, 3, ROM_COPY, 0},
    };
    const RomLoad bios[] = {
        {"a", ca, 4, 0, 0, 4, ROM_SWAP16, 1},
        {"b", cb, 4, 0, 0, 4, ROM_LINEAR, 2},
    };
    const RomRegion regions[] = {
        {"wide", 16, 0xff, wide, 2}, {"patched", 8, 0, patched, 3}, {"bios", 4, 0, bios, 2},
    };
    const char *const options[] = {"one", "two"};
    const RomGame game = {"test", NULL, NULL, NULL, NULL, NULL, "Test", regions, 3, options, 2, 2};

    RomSet rom;
    char error[128];
    size_t size;
    if (rom_load(&game, 0, &zip, 1, &rom, error, sizeof error)) {
        printf("FAIL load: %s\n", error);
        return 1;
    }
    /* BYTE32 puts a at 0, 4, 8, 12; SWAP32 from 2 puts b's swapped words at 3, 2 then 7, 6 */
    expect("BYTE32 and SWAP32", rom_region(&rom, "wide", &size),
           "\x01\xff\x06\x05\x02\xff\x08\x07\x03\xff\xff\xff\x04\xff\xff\xff", 16);
    expect("source, fill and copy", rom_region(&rom, "patched", &size),
           "\x03\x04\xee\xee\xff\x06\x05\x00", 8);
    expect("default BIOS option", rom_region(&rom, "bios", &size), "\x05\x06\x07\x08", 4);
    rom_unload(&rom);
    if (rom_load(&game, 1, &zip, 1, &rom, error, sizeof error)) {
        printf("FAIL BIOS 1: %s\n", error);
        return 1;
    }
    expect("BIOS option 1", rom_region(&rom, "bios", &size), "\x02\x01\x04\x03", 4);
    rom_unload(&rom);

    const RomLoad outside[] = {{"a", ca, 4, 0, 14, 4, ROM_BYTE16, 0}};
    const RomRegion small[] = {{"small", 16, 0, outside, 1}};
    const RomGame bad = {"bad", NULL, NULL, NULL, NULL, NULL, "Bad", small, 1, NULL, 0, 0};
    if (!rom_load(&bad, 0, &zip, 1, &rom, error, sizeof error) || !strstr(error, "load outside region")) {
        printf("FAIL bounds: %s\n", error);
        ++failures;
    }
    if (!rom_load(&game, 3, &zip, 1, &rom, error, sizeof error) || !strstr(error, "no such BIOS option")) {
        printf("FAIL BIOS range: %s\n", error);
        ++failures;
    }
    if (!failures)
        printf("romset: all checks passed\n");
    return failures != 0;
}
