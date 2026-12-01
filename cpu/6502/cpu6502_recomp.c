/* Shared NMOS 6502 analyzer and constant-operand block emitter. */
#include "cpu6502_recomp.h"
#include "c6502.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { ADDRESS_SPACE = 65536, BLOCK_LIMIT = 12 };

typedef struct {
    uint8_t code[ADDRESS_SPACE], valid[ADDRESS_SPACE];
    uint8_t reachable[ADDRESS_SPACE], entry[ADDRESS_SPACE];
    uint16_t pending[ADDRESS_SPACE];
    unsigned count;
} Bank;

static void enqueue(Bank *b, uint16_t pc, int entry) {
    if (!b->valid[pc]) return;
    if (entry) b->entry[pc] = 1;
    if (!b->reachable[pc]) {
        b->reachable[pc] = 1;
        b->pending[b->count++] = pc;
    }
}

static int ends_block(const Op *op) {
    return is_branch(op->mn) || !strcmp(op->mn, "JMP") || !strcmp(op->mn, "JSR") ||
           !strcmp(op->mn, "RTI") || !strcmp(op->mn, "RTS") ||
           !strcmp(op->mn, "BRK") || !strcmp(op->mn, "KIL");
}

/* Keep opcode, operands and constant dummy reads inside the source page.
 * In particular, never fold a fetch from a mapper hotspot or I/O. */
static int instruction(const Cpu6502Recomp *r, const Bank *b, unsigned pc) {
    if ((pc >> r->page_shift) != ((pc + 3) >> r->page_shift)) return 0;
    for (unsigned i = 0; i < 4; ++i)
        if (!b->valid[pc + i]) return 0;
    return 1;
}

static void discover(const Cpu6502Recomp *r, Bank *b, unsigned bank) {
    memset(b, 0, sizeof *b);
    for (unsigned pc = 0; pc < ADDRESS_SPACE; ++pc) {
        int value = r->code(r->context, bank, (uint16_t)pc);
        if (value < 0) continue;
        b->valid[pc] = 1;
        b->code[pc] = (uint8_t)value;
        if (r->trace && (r->trace->bits[bank][pc / 8] & (1u << (pc % 8))))
            enqueue(b, (uint16_t)pc, 0);
    }
    for (size_t i = 0; i < r->entry_count; ++i) enqueue(b, r->entries[i], 1);
    for (unsigned i = 0; i < b->count; ++i) {
        unsigned pc = b->pending[i];
        if (!instruction(r, b, pc)) continue;
        const Op *op = &OPS[b->code[pc]];
        uint16_t next = (uint16_t)(pc + op->size);
        if (is_branch(op->mn))
            enqueue(b, (uint16_t)(next + (int8_t)b->code[pc + 1]), 1);
        else if ((!strcmp(op->mn, "JMP") || !strcmp(op->mn, "JSR")) &&
                 !strcmp(op->mode, "ABS"))
            enqueue(b, (uint16_t)(b->code[pc + 1] | b->code[pc + 2] << 8), 1);
        if (!ends_block(op) || is_branch(op->mn) || !strcmp(op->mn, "JSR"))
            enqueue(b, next, ends_block(op));
    }
}

static void emit_instruction(Buf *out, const Bank *b, unsigned at, const Op *op) {
    bprintf(out, "    {\n        (void)fetch_k(c, 0x%04x, 0x%02x);\n"
                 "        c->pc = 0x%04x;\n", at, b->code[at], at + op->size);
    uint32_t pc = at + 1;
    unsigned fetched = 0;
    int jump = 0;
    Lines lines;
    body(op, &lines);
    for (int i = 0; i < lines.n; ++i) {
        if (!*lines.s[i]) continue;
        bprintf(out, "        ");
        template_expand(out, lines.s[i], jump ? NULL : &pc, b->code, 0xffff, at, &fetched, &jump);
        bprintf(out, "\n");
    }
    bprintf(out, "    }\n");
}

void cpu6502_recomp_emit(const Cpu6502Recomp *r, const char *path,
                         const uint8_t *image, size_t size, int embed) {
    Bank *b = malloc(sizeof *b);
    if (!b) { fprintf(stderr, "6502 recompiler: out of memory\n"); exit(1); }
    ops_init();
    Buf out = {0}, lookup = {0};
    bprintf(&out, "/* Generated 6502 code. */\n#include \"cpu6502_recomp.h\"\n"
                  "#include \"cpu6502_ops.h\"\n#include \"%s\"\n", r->header);
    unsigned blocks = 0, instructions = 0;
    Buf code = {0};
    for (unsigned bank = 0; bank < r->banks; ++bank) {
        discover(r, b, bank);
        for (unsigned at = 0; at < ADDRESS_SPACE; ++at) {
            if (!b->reachable[at] || !instruction(r, b, at)) continue;
            unsigned pc = at, count = 0;
            char stop[256];
            r->block_stop(r->context, bank, (uint16_t)at, stop, sizeof stop);
            code.len = 0;
            for (;;) {
                const Op *op = &OPS[b->code[pc]];
                emit_instruction(&code, b, pc, op);
                ++count;
                unsigned next = pc + op->size;
                if (ends_block(op) || count == BLOCK_LIMIT || (next >> r->page_shift) != (at >> r->page_shift) ||
                    !b->reachable[next] || b->entry[next] || !instruction(r, b, next)) break;
                bprintf(&code, "    if (c->poll_prev || c->yield || %s) return %u;\n", stop, count);
                pc = next;
            }
            bprintf(&out, "static unsigned block_%u_%04x(Cpu *c) {\n", bank, at);
            if (count > 1) bprintf(&out, "    %s\n", r->block_decl);
            bprintf(&out, "%s    return %u;\n}\n", code.s, count);
            bprintf(&lookup, "    case 0x%06x: return block_%u_%04x;\n", (bank << 16) | at, bank, at);
            at = pc;
            ++blocks;
            instructions += count;
        }
    }
    free(code.s);
    free(b);
    bprintf(&out, "static Cpu6502Block lookup(unsigned bank, uint16_t pc) {\n"
                  "    switch ((bank << 16) | pc) {\n%s"
                  "    default: return NULL;\n    }\n}\n", lookup.s ? lookup.s : "");
    free(lookup.s);
    if (embed) {
        bprintf(&out, "static const uint8_t rom[] = {\n");
        for (size_t i = 0; i < size; ++i)
            bprintf(&out, "%s0x%02x,", i && i % 16 == 0 ? "\n" : "", image[i]);
        bprintf(&out, "\n};\n");
    }
    bprintf(&out, "const Cpu6502Program cpu6502_program = {0x%08xu, %zu, %s, lookup};\n",
            cpu6502_rom_hash(image, size), size, embed ? "rom" : "NULL");
    buf_write_file(path, &out);
    free(out.s);
    printf("recompiled %u instructions in %u blocks\n", instructions, blocks);
}
