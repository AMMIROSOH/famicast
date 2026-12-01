/* SingleStepTests huc6280 on a flat 2 MB physical bus (tests/pce/test_cpu.py).
 *
 *   huc6280_tests [-v] FILE...
 *   huc6280_tests self      what the corpus does not cover: reset, interrupts
 *
 * Runs one instruction per test from the initial state and compares the
 * final one (A X Y S P PC, the MPRs, the RAM listed), the cycle count and
 * every cycle's bus access (read or write, address, data; idle cycles have
 * neither). The corpus records at most 500 cycles and 500 RAM bytes a test:
 * a longer block transfer reads bytes it does not list, so those tests get
 * their reads from the recorded cycles and are checked on the cycle count
 * and the recorded cycles only. Nor does it record the last value TAM
 * wrote, which TMA #0 reads: it is taken from the expected A. Prints
 * "FILE: passed/total" and, with -v, the first failures.
 *
 * File format (the corpus' .json.bin, transcode_json.py), little endian:
 * u32 count; per test: i32 size, char name[50], u32 opcode, the initial
 * and the final state, u32 cycles, u32 n, n x u32 (bit 0 read, 1 write,
 * 2 dummy, 3-23 address, 24-31 data). A state: i32 size, u8 A X Y S P,
 * u16 PC, u8 MPR[8], i32 m, m x (u32 address, u8 value). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "huc6280_cpu.h"

enum { MEM = 1 << 21, LOG = 512 };
static uint8_t mem[MEM];
static uint32_t got[LOG];  /* as the corpus packs them, without the dummy bit */
static unsigned ngot;
static int vdc_port;       /* ST0-2: their write goes to the VDC, which the corpus does not log */
static const uint8_t *replay;  /* a cut-short test's recorded cycles: reads return their data */
static uint32_t nreplay;

static void log_cycle(int rw, uint32_t a, uint8_t v) {
    if (ngot < LOG) got[ngot] = rw ? (uint32_t)rw | a << 3 | (uint32_t)v << 24 : 0;
    ngot++;
}
uint8_t huc6280_read(Huc6280 *c, uint32_t a) {
    (void)c;
    if (ngot < nreplay) mem[a] = replay[ngot * 4 + 3];
    log_cycle(1, a, mem[a]);
    return mem[a];
}
void huc6280_write(Huc6280 *c, uint32_t a, uint8_t v) {
    (void)c;
    if (vdc_port && (a & ~3u) == 0x1FE000) { log_cycle(0, 0, 0); return; }
    mem[a] = v;
    log_cycle(2, a, v);
}
void huc6280_clock(Huc6280 *c) { (void)c; log_cycle(0, 0, 0); }

typedef struct {
    uint8_t a, x, y, s, p, mpr[8];
    uint16_t pc;
    uint32_t n;
    const uint8_t *ram;  /* n x (u32 address, u8 value) */
} State;

static const uint8_t *p_, *end_;
static uint32_t u32(void) { uint32_t v; memcpy(&v, p_, 4); p_ += 4; return v; }

static int state(State *s) {
    const uint8_t *start = p_;
    uint32_t size = u32();
    if (size < 23 || (size_t)(end_ - start) < size) return 0;
    s->a = p_[0], s->x = p_[1], s->y = p_[2], s->s = p_[3], s->p = p_[4];
    s->pc = (uint16_t)(p_[5] | p_[6] << 8);
    memcpy(s->mpr, p_ + 7, 8);
    p_ += 15;
    s->n = u32();
    s->ram = p_;
    if ((size_t)(end_ - p_) < (size_t)s->n * 5) return 0;
    p_ = start + size;
    return 1;
}
static uint32_t ram_addr(const State *s, uint32_t i) {
    uint32_t a;
    memcpy(&a, s->ram + i * 5, 4);
    return a & (MEM - 1);
}

static int run_file(const char *path, int verbose) {
    FILE *f = fopen(path, "rb");
    if (!f) { perror(path); return 0; }
    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    uint8_t *buf = malloc((size_t)size);
    if (!buf || fread(buf, 1, (size_t)size, f) != (size_t)size) { fprintf(stderr, "%s: read error\n", path); fclose(f); free(buf); return 0; }
    fclose(f);
    p_ = buf, end_ = buf + size;
    uint32_t count = u32(), passed = 0, shown = 0;
    for (uint32_t t = 0; t < count; t++) {
        const uint8_t *test = p_;
        uint32_t tsize = u32();
        char name[51] = {0};
        memcpy(name, p_, 50);
        p_ += 50;
        uint32_t opcode = u32();
        State in, out;
        if (!state(&in) || !state(&out)) { fprintf(stderr, "%s: test %u broken\n", path, t); break; }
        uint32_t cycles = u32(), n = u32();
        const uint8_t *want = p_;

        for (uint32_t i = 0; i < in.n; i++) mem[ram_addr(&in, i)] = in.ram[i * 5 + 4];
        Huc6280 c = {0};
        c.a = in.a, c.x = in.x, c.y = in.y, c.s = in.s, c.p = in.p, c.pc = in.pc;
        memcpy(c.mpr, in.mpr, 8);
        c.mpr_latch = out.a;
        int cut = n < cycles;
        replay = want, nreplay = cut ? n : 0;
        ngot = 0;
        vdc_port = opcode == 0x03 || opcode == 0x13 || opcode == 0x23;
        huc6280_step(&c);

        char why[160] = "";
        if (!cut && (c.a != out.a || c.x != out.x || c.y != out.y || c.s != out.s || c.p != out.p ||
                     c.pc != out.pc || memcmp(c.mpr, out.mpr, 8)))
            snprintf(why, sizeof why, "regs A%02X X%02X Y%02X S%02X P%02X PC%04X, want A%02X X%02X Y%02X S%02X P%02X PC%04X",
                     c.a, c.x, c.y, c.s, c.p, c.pc, out.a, out.x, out.y, out.s, out.p, out.pc);
        for (uint32_t i = 0; !cut && !*why && i < out.n; i++) {
            uint32_t a = ram_addr(&out, i);
            if (mem[a] != out.ram[i * 5 + 4])
                snprintf(why, sizeof why, "RAM $%06X = %02X, want %02X", a, mem[a], out.ram[i * 5 + 4]);
        }
        if (!*why && ngot != cycles) snprintf(why, sizeof why, "%u cycles, want %u", ngot, cycles);
        for (uint32_t i = 0; !*why && i < n && i < LOG; i++) {
            uint32_t w;
            memcpy(&w, want + i * 4, 4);
            if (!(w & 3)) w = 0;
            w &= ~4u;  /* the dummy pin: not modelled */
            if (got[i] != w)
                snprintf(why, sizeof why, "cycle %u: %c%c $%06X %02X, want %c%c $%06X %02X", i,
                         got[i] & 1 ? 'r' : '-', got[i] & 2 ? 'w' : '-', got[i] >> 3 & 0x1FFFFF, got[i] >> 24,
                         w & 1 ? 'r' : '-', w & 2 ? 'w' : '-', w >> 3 & 0x1FFFFF, w >> 24);
        }
        if (*why) {
            if (verbose && shown++ < 10) printf("  %s: %s\n", name, why);
        } else {
            passed++;
        }
        /* clean up: what the test set and wrote */
        for (uint32_t i = 0; i < in.n; i++) mem[ram_addr(&in, i)] = 0;
        for (uint32_t i = 0; i < out.n; i++) mem[ram_addr(&out, i)] = 0;
        for (uint32_t i = 0; i < ngot && i < LOG; i++)
            if (got[i] & 2) mem[got[i] >> 3 & 0x1FFFFF] = 0;
        if (ngot > LOG) memset(mem, 0, sizeof mem);
        p_ = test + tsize;
    }
    printf("%s: %u/%u\n", path, passed, count);
    free(buf);
    return passed == count;
}

/* Reset, an interrupt's entry and vector priority, CLI's one-instruction delay. */
static int self_test(void) {
    int failures = 0;
#define CHECK(cond) do { if (!(cond)) { printf("FAIL line %d: %s\n", __LINE__, #cond); failures++; } } while (0)
    memset(mem, 0, sizeof mem);
    mem[0x1FFE] = 0x00, mem[0x1FFF] = 0xE0;  /* MPR7 = 0 after reset: $FFFE is physical $1FFE */
    mem[0x1FF8] = 0x34, mem[0x1FF9] = 0x12;  /* IRQ1 */
    mem[0x1FFA] = 0x78, mem[0x1FFB] = 0x56;  /* timer */
    mem[0x0000] = 0x58, mem[0x0001] = 0xEA;  /* $E000: CLI, NOP */
    Huc6280 c = {0};
    c.mpr[1] = 0xF8, c.s = 0xFF, c.p = HUC_FLAG_T | HUC_FLAG_D, c.fast = 1;
    huc6280_reset(&c);
    CHECK(c.pc == 0xE000 && c.p == HUC_FLAG_I && !c.fast && c.mpr[7] == 0);
    c.irq = HUC_IRQ1 | HUC_TIMER;
    huc6280_step(&c);  /* CLI: I was set on its last cycle, so nothing yet */
    CHECK(c.pc == 0xE001 && !(c.p & HUC_FLAG_I));
    huc6280_step(&c);  /* NOP, sampled with I clear */
    CHECK(c.pc == 0xE002 && c.pending == (HUC_IRQ1 | HUC_TIMER));
    c.p |= HUC_FLAG_T | HUC_FLAG_D;
    uint64_t before = c.cycles;
    huc6280_step(&c);  /* the timer first */
    CHECK(c.cycles - before == 8 && c.pc == 0x5678 && c.s == 0xFC && c.p == HUC_FLAG_I);
    CHECK(mem[0x1F01FF] == 0xE0 && mem[0x1F01FE] == 0x02 && mem[0x1F01FD] == (HUC_FLAG_T | HUC_FLAG_D));
    c.p &= ~HUC_FLAG_I, c.irq = HUC_IRQ1, c.pending = HUC_TIMER | HUC_IRQ1;  /* the timer dropped since the sample */
    huc6280_step(&c);
    CHECK(c.pc == 0x1234);
    if (!failures) puts("self: all checks passed");
    return failures == 0;
}

int main(int argc, char **argv) {
    if (argc == 2 && !strcmp(argv[1], "self")) return self_test() ? 0 : 1;
    int verbose = 0, ok = 1, files = 0;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "-v")) { verbose = 1; continue; }
        ok &= run_file(argv[i], verbose);
        files++;
    }
    if (!files) {
        fprintf(stderr, "usage: huc6280_tests [-v] FILE...\n");
        return 2;
    }
    return ok ? 0 : 1;
}
