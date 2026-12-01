/* pcerecomp ROM -o OUT.c [--misses TRACE]...
 *
 * Recompiles the reachable HuC6280 instructions of a HuCard into C basic
 * blocks. Code is keyed by the 8 KB ROM page mapped at its address and the
 * address, so a bank switch never runs the wrong code. A block runs
 * instruction after instruction and returns to the runtime when the frame
 * is over, an interrupt is due, or the page under it changed (TAM, Street
 * Fighter II's mapper); every instruction is also an entry point (a switch
 * at the top), and a block chains to the next one when that is known here.
 * Operand bytes and addresses are constants; every cycle still happens.
 *
 * Entry points: the vectors, "MISS $PC page P" lines from pce_headless
 * --misses, and what those reach in the same 8 KB (plus page 0 at $E000,
 * where it starts). Instructions that end at or cross an 8 KB boundary and
 * code in RAM stay in the interpreter. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "file.h"
#include "huc6280.h"
#include "pce.h"

#define MAX_BLOCK 256
#define NONE 0xFFFFFFFFu

typedef struct { unsigned page; uint16_t pc; } At;
typedef struct {
    At at;
    uint16_t next;
    uint32_t target;    /* a constant target in the same 8 KB, else NONE */
    uint8_t jump;       /* leaves the straight line, or may (a branch) */
    uint8_t falls;      /* can go on to `next` */
    unsigned block;
} Ins;

typedef struct {
    const Pce *m;
    unsigned pages;
    At *pending;
    size_t npending, cap_pending;
    Ins *ins;
    size_t n, cap;
    uint8_t *seen;         /* by pce_code_index: 1 = queued */
    uint8_t mem[0x10000];  /* the page being decoded, at all eight places */
    unsigned mem_page;
} Work;

static Pce machine;

static void *grow(void *p, size_t n, size_t *cap, size_t size) {
    if (n < *cap) return p;
    *cap = *cap ? *cap * 2 : 1024;
    p = realloc(p, *cap * size);
    if (!p) { fprintf(stderr, "pcerecomp: out of memory\n"); exit(1); }
    return p;
}

static void add(Work *w, unsigned page, uint16_t pc) {
    if (page >= w->pages || w->seen[pce_code_index(page, pc)]) return;
    w->seen[pce_code_index(page, pc)] = 1;
    w->pending = grow(w->pending, w->npending, &w->cap_pending, sizeof *w->pending);
    w->pending[w->npending++] = (At){page, pc};
}

static void map_page(Work *w, unsigned page) {
    if (w->mem_page == page) return;
    for (unsigned s = 0; s < 8; s++) memcpy(w->mem + s * 0x2000, w->m->rom + (size_t)page * 0x2000, 0x2000);
    w->mem_page = page;
}

/* The instruction at `at`; with `o`, its C too. 0: left to the interpreter. */
static int decode(Work *w, At at, Ins *i, Buf *o) {
    map_page(w, at.page);
    uint8_t op = w->mem[at.pc];
    uint32_t p = (uint32_t)at.pc + 1;
    unsigned fetched = 0;
    int jump = 0, branch = 0;
    Lines l;
    Buf text = {0};
    huc6280_body(op, &l);
    for (int k = 0; k < l.n; k++) {
        if (strstr(l.s[k], "@B")) branch = 1;
        bprintf(&text, "        ");
        template_expand(&text, l.s[k], &p, w->mem, 0xFFFF, at.pc, &fetched, &jump);
        bprintf(&text, "\n");
    }
    int ok = (unsigned)at.pc >> 13 == p >> 13;  /* not over, nor up to, the 8 KB boundary */
    if (ok) {
        int call = op == 0x20 || op == 0x44;  /* JSR, BSR */
        *i = (Ins){at, (uint16_t)p, NONE, (uint8_t)(jump || branch), (uint8_t)(!jump || call), 0};
        uint32_t t = NONE;
        if (op == 0x4C || op == 0x20) t = w->mem[at.pc + 1] | (uint32_t)w->mem[at.pc + 2] << 8;  /* JMP abs, JSR */
        else if (branch || op == 0x80 || op == 0x44) t = (uint16_t)(p + (int8_t)w->mem[p - 1]);  /* BRA, BSR */
        if (t != NONE && t >> 13 == (uint32_t)at.pc >> 13) i->target = t;
        else if (t != NONE && t >= 0xE000) add(w, 0, (uint16_t)t);
    }
    if (ok && o) {
        char mn[4], mode[4];
        huc6280_name(op, mn, mode);
        bprintf(o, "i_%04X:  /* %s %s */\n", at.pc, mn, mode);
        bprintf(o, "    c->t = c->p & HUC_FLAG_T;\n    c->p &= ~HUC_FLAG_T;\n");
        bprintf(o, "    fetch_k(c, 0x%04X, 0x%02X);\n    c->pc = 0x%04X;\n    {\n%s    }\n", at.pc, op, (unsigned)p, text.s);
    }
    free(text.s);
    return ok;
}

static int by_at(const void *x, const void *y) {
    const At *a = &((const Ins *)x)->at, *b = &((const Ins *)y)->at;
    if (a->page != b->page) return a->page < b->page ? -1 : 1;
    return (a->pc > b->pc) - (a->pc < b->pc);
}

static const Ins *find(const Work *w, unsigned page, uint32_t pc) {
    Ins key = {{page, (uint16_t)pc}, 0, 0, 0, 0, 0};
    return pc == NONE ? NULL : bsearch(&key, w->ins, w->n, sizeof *w->ins, by_at);
}

static void load_misses(Work *w, const char *path) {
    FILE *f = fopen(path, "r");
    if (!f) return;  /* a game's own .misses need not exist yet */
    char line[128];
    unsigned pc, page;
    while (fgets(line, sizeof line, f))
        if (sscanf(line, "MISS $%x page %u", &pc, &page) == 2 && pc < 0x10000) add(w, page, (uint16_t)pc);
    fclose(f);
}

static void recompile(Work *w, Buf *o) {
    /* 1. every instruction reachable from the entry points */
    while (w->npending) {
        At at = w->pending[--w->npending];
        Ins i;
        if (!decode(w, at, &i, NULL)) continue;
        w->ins = grow(w->ins, w->n, &w->cap, sizeof *w->ins);
        w->ins[w->n++] = i;
        if (i.falls) add(w, at.page, i.next);
        if (i.target != NONE) add(w, at.page, (uint16_t)i.target);
    }
    /* 2. blocks: runs of consecutive instructions, ended by a jump */
    if (w->n) qsort(w->ins, w->n, sizeof *w->ins, by_at);
    unsigned nblocks = 0, len = 0;
    for (size_t i = 0; i < w->n; i++, len++) {
        const Ins *prev = i ? &w->ins[i - 1] : NULL;
        if (!prev || prev->at.page != w->ins[i].at.page || prev->next != w->ins[i].at.pc || prev->jump || len == MAX_BLOCK)
            nblocks++, len = 0;
        w->ins[i].block = nblocks - 1;
    }

    bprintf(o, "/* Generated by pcerecomp. Do not edit. */\n#include \"huc6280_ops.h\"\n#include \"recomp_rt.h\"\n\n");
    for (unsigned b = 0; b < nblocks; b++) bprintf(o, "static void b%u(Huc6280 *c);\n", b);

    /* 3. the blocks */
    for (size_t first = 0, last; first < w->n; first = last + 1) {
        unsigned b = w->ins[first].block, page = w->ins[first].at.page;
        for (last = first; last + 1 < w->n && w->ins[last + 1].block == b; last++) {}
        bprintf(o, "\nstatic void b%u(Huc6280 *c) {  /* page %u */\n    Pce *const m = c->bus;\n    switch (c->pc) {\n", b, page);
        for (size_t k = first; k <= last; k++) bprintf(o, "    case 0x%04X: goto i_%04X;\n", w->ins[k].at.pc, w->ins[k].at.pc);
        bprintf(o, "    default: return;\n    }\n");
        for (size_t k = first; k <= last; k++) {
            Ins i;
            decode(w, w->ins[k].at, &i, o);
            bprintf(o, "    if (PCE_STOP(m, c)) return;\n");
            if (w->mem[i.at.pc] == 0x53 || w->m->sf2)  /* TAM; with the mapper any write */
                bprintf(o, "    if (pce_page_at(m, 0x%04X) != %u) return;\n", i.at.pc, page);
        }
        const Ins *end = &w->ins[last];
        uint32_t to[2] = {end->target, end->falls ? end->next : NONE};
        for (int k = 0; k < 2; k++) {
            const Ins *t = find(w, page, to[k]);
            if (!t) continue;
            bprintf(o, "    if (c->pc == 0x%04X) ", t->at.pc);
            if (t->block == b) bprintf(o, "goto i_%04X;\n", t->at.pc);
            else bprintf(o, "RECOMP_CHAIN(b%u);\n", t->block);
        }
        bprintf(o, "}\n");
    }

    /* 4. the lookup: any instruction's block, by page and address */
    bprintf(o, "\nstatic PceRecompFn lookup(uint16_t pc, unsigned page) {\n    switch (page) {\n");
    for (size_t i = 0; i < w->n;) {
        unsigned page = w->ins[i].at.page;
        bprintf(o, "    case %u:\n        switch (pc) {\n", page);
        for (; i < w->n && w->ins[i].at.page == page; i++)
            bprintf(o, "        case 0x%04X: return b%u;\n", w->ins[i].at.pc, w->ins[i].block);
        bprintf(o, "        }\n        break;\n");
    }
    bprintf(o, "    }\n    return NULL;\n}\n\nstatic const PceRecompProgram program = {0x%08Xu, lookup};\n", w->m->crc);
    bprintf(o, "const PceRecompProgram *const pce_recomp_program = &program;\n");
    fprintf(stderr, "pcerecomp: %u instructions in %u blocks\n", (unsigned)w->n, nblocks);
}

static void usage(void) {
    fprintf(stderr, "usage: pcerecomp ROM -o OUT.c [--misses TRACE]...\n");
    exit(2);
}

int main(int argc, char **argv) {
    const char *rom = NULL, *out = NULL;
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "-o") && i + 1 < argc) out = argv[++i];
        else if (!strcmp(argv[i], "--misses") && i + 1 < argc) i++;  /* read below */
        else if (argv[i][0] != '-' && !rom) rom = argv[i];
        else usage();
    }
    if (!rom || !out) usage();
    size_t size;
    uint8_t *data = file_read(rom, &size);
    if (!data || pce_load(&machine, data, size)) {
        fprintf(stderr, "%s: not a HuCard image\n", rom);
        return 1;
    }
    free(data);
    static Work w;
    w.m = &machine;
    w.pages = (unsigned)(machine.rom_size / 0x2000);
    w.mem_page = NONE;
    w.seen = calloc(pce_code_index(w.pages, 0), 1);
    if (!w.seen) return 1;
    for (unsigned v = 0x1FF6; v < 0x2000; v += 2) {
        uint16_t pc = (uint16_t)(machine.rom[v] | machine.rom[v + 1] << 8);
        if (pc >= 0xE000) add(&w, 0, pc);
    }
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--misses")) load_misses(&w, argv[++i]);
        else if (!strcmp(argv[i], "-o")) i++;
    }
    Buf o = {0};
    recompile(&w, &o);
    buf_write_file(out, &o);
    free(o.s);
    free(w.pending);
    free(w.ins);
    free(w.seen);
    pce_free(&machine);
    return 0;
}
