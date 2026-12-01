/* HuC6280 instruction templates: the opcode table and the C of each
 * instruction, for the interpreter's switch (huc6280_gen) and
 * recompiled blocks (systems/pce/recomp), so instruction semantics exist once.
 *
 * The HuC6280 is a 65C02 with more instructions (block transfers, ST0-2,
 * TAM/TMA, the T flag's memory operations, ...) and its own timing: no page
 * crossing penalties, an idle cycle after most address computations. Every
 * rd()/wr()/idle() is one CPU cycle; the sequences follow Mesen2's PceCpu
 * (GPL-3.0, read) and are checked cycle by cycle against SingleStepTests
 * huc6280 (cpu/huc6280/huc6280_tests.c). The opcode fetch is done by the
 * caller. Helpers (rd, wr, idle, push, pull, op_*) live in huc6280_ops.h.
 * Every use of the PC is a marker (core/recomp/template.h). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "huc6280.h"

/* 16x16 grids, row = high nibble. BBR/BBS/RMB/SMB: the bit is (op >> 4) & 7. */
static const char MNEMONICS[] =
    "BRK ORA SXY ST0 TSB ORA ASL RMB PHP ORA ASL NOP TSB ORA ASL BBR "
    "BPL ORA ORA ST1 TRB ORA ASL RMB CLC ORA INC NOP TRB ORA ASL BBR "
    "JSR AND SAX ST2 BIT AND ROL RMB PLP AND ROL NOP BIT AND ROL BBR "
    "BMI AND AND NOP BIT AND ROL RMB SEC AND DEC NOP BIT AND ROL BBR "
    "RTI EOR SAY TMA BSR EOR LSR RMB PHA EOR LSR NOP JMP EOR LSR BBR "
    "BVC EOR EOR TAM CSL EOR LSR RMB CLI EOR PHY NOP NOP EOR LSR BBR "
    "RTS ADC CLA NOP STZ ADC ROR RMB PLA ADC ROR NOP JMP ADC ROR BBR "
    "BVS ADC ADC TII STZ ADC ROR RMB SEI ADC PLY NOP JMP ADC ROR BBR "
    "BRA STA CLX TST STY STA STX SMB DEY BIT TXA NOP STY STA STX BBS "
    "BCC STA STA TST STY STA STX SMB TYA STA TXS NOP STZ STA STZ BBS "
    "LDY LDA LDX TST LDY LDA LDX SMB TAY LDA TAX NOP LDY LDA LDX BBS "
    "BCS LDA LDA TST LDY LDA LDX SMB CLV LDA TSX NOP LDY LDA LDX BBS "
    "CPY CMP CLY TDD CPY CMP DEC SMB INY CMP DEX NOP CPY CMP DEC BBS "
    "BNE CMP CMP TIN CSH CMP DEC SMB CLD CMP PHX NOP NOP CMP DEC BBS "
    "CPX SBC NOP TIA CPX SBC INC SMB INX SBC NOP NOP CPX SBC INC BBS "
    "BEQ SBC SBC TAI SET SBC INC SMB SED SBC PLX NOP NOP SBC INC BBS ";

/* ZIN (zp), AXI (abs,X) for JMP, ZRL zp + relative (BBR/BBS), BLK block
 * transfer, #ZP #ZX #AB #AX: TST's immediate then zp, zp,X, abs, abs,X. */
static const char MODES[] =
    "IMM IZX IMP IMM ZP  ZP  ZP  ZP  IMP IMM ACC IMP ABS ABS ABS ZRL "
    "REL IZY ZIN IMM ZP  ZPX ZPX ZP  IMP ABY ACC IMP ABS ABX ABX ZRL "
    "ABS IZX IMP IMM ZP  ZP  ZP  ZP  IMP IMM ACC IMP ABS ABS ABS ZRL "
    "REL IZY ZIN IMP ZPX ZPX ZPX ZP  IMP ABY ACC IMP ABX ABX ABX ZRL "
    "IMP IZX IMP IMM REL ZP  ZP  ZP  IMP IMM ACC IMP ABS ABS ABS ZRL "
    "REL IZY ZIN IMM IMP ZPX ZPX ZP  IMP ABY IMP IMP IMP ABX ABX ZRL "
    "IMP IZX IMP IMP ZP  ZP  ZP  ZP  IMP IMM ACC IMP IND ABS ABS ZRL "
    "REL IZY ZIN BLK ZPX ZPX ZPX ZP  IMP ABY IMP IMP AXI ABX ABX ZRL "
    "REL IZX IMP #ZP ZP  ZP  ZP  ZP  IMP IMM IMP IMP ABS ABS ABS ZRL "
    "REL IZY ZIN #AB ZPX ZPX ZPY ZP  IMP ABY IMP IMP ABS ABX ABX ZRL "
    "IMM IZX IMM #ZX ZP  ZP  ZP  ZP  IMP IMM IMP IMP ABS ABS ABS ZRL "
    "REL IZY ZIN #AX ZPX ZPX ZPY ZP  IMP ABY IMP IMP ABX ABX ABY ZRL "
    "IMM IZX IMP BLK ZP  ZP  ZP  ZP  IMP IMM IMP IMP ABS ABS ABS ZRL "
    "REL IZY ZIN BLK IMP ZPX ZPX ZP  IMP ABY IMP IMP IMP ABX ABX ZRL "
    "IMM IZX IMP BLK ZP  ZP  ZP  ZP  IMP IMM IMP IMP ABS ABS ABS ZRL "
    "REL IZY ZIN BLK IMP ZPX ZPX ZP  IMP ABY IMP IMP IMP ABX ABX ZRL ";

static void field(const char *grid, int op, char *out) {
    memcpy(out, grid + op * 4, 3);
    out[3] = 0;
    if (out[2] == ' ') out[2] = 0;
}

void huc6280_name(int op, char *mn, char *mode) {
    field(MNEMONICS, op, mn);
    field(MODES, op, mode);
}

static int is(const char *mn, const char *list) {
    size_t n = strlen(mn);
    for (const char *p = list; (p = strstr(p, mn)); p += n)
        if ((p == list || p[-1] == ' ') && (p[n] == ' ' || p[n] == 0)) return 1;
    return 0;
}

#define FIND(table, key) find((const char *const *)(table), sizeof(table) / sizeof(table[0]), \
                              sizeof(table[0]) / sizeof(char *), key)

static const char *const *find(const char *const *t, size_t rows, size_t cols, const char *key) {
    for (size_t r = 0; r < rows; r++)
        if (!strcmp(t[r * cols], key)) return t + r * cols;
    return NULL;
}

/* After the dummy read at the PC every implied instruction does. */
static const char *const IMPLIED[][2] = {
    {"CLC", "c->p &= ~HUC_FLAG_C;"}, {"SEC", "c->p |= HUC_FLAG_C;"},
    {"CLI", "c->p &= ~HUC_FLAG_I;"}, {"SEI", "c->p |= HUC_FLAG_I;"},
    {"CLD", "c->p &= ~HUC_FLAG_D;"}, {"SED", "c->p |= HUC_FLAG_D;"}, {"CLV", "c->p &= ~HUC_FLAG_V;"},
    {"SET", "c->p |= HUC_FLAG_T;"},
    {"TAX", "c->x = c->a; nz(c, c->x);"}, {"TAY", "c->y = c->a; nz(c, c->y);"},
    {"TXA", "c->a = c->x; nz(c, c->a);"}, {"TYA", "c->a = c->y; nz(c, c->a);"},
    {"TSX", "c->x = c->s; nz(c, c->x);"}, {"TXS", "c->s = c->x;"},
    {"INX", "c->x++; nz(c, c->x);"}, {"INY", "c->y++; nz(c, c->y);"},
    {"DEX", "c->x--; nz(c, c->x);"}, {"DEY", "c->y--; nz(c, c->y);"},
    {"CLA", "c->a = 0;"}, {"CLX", "c->x = 0;"}, {"CLY", "c->y = 0;"},
    {"SXY", "idle(c); uint8_t t = c->x; c->x = c->y; c->y = t;"},
    {"SAX", "idle(c); uint8_t t = c->a; c->a = c->x; c->x = t;"},
    {"SAY", "idle(c); uint8_t t = c->a; c->a = c->y; c->y = t;"},
    {"CSL", "c->fast = 0; idle(c);"}, {"CSH", "c->fast = 1; idle(c);"},  /* the last cycle at the new speed */
    {"PHA", "push(c, c->a);"}, {"PHX", "push(c, c->x);"}, {"PHY", "push(c, c->y);"},
    {"PHP", "push(c, c->p | HUC_FLAG_B);"},
    {"PLA", "idle(c); c->a = pull(c); nz(c, c->a);"}, {"PLX", "idle(c); c->x = pull(c); nz(c, c->x);"},
    {"PLY", "idle(c); c->y = pull(c); nz(c, c->y);"}, {"PLP", "idle(c); c->p = pull(c) & ~HUC_FLAG_B;"},
    {"NOP", ""},
};

static const char *const BRANCH_COND[][2] = {
    {"BPL", "!(c->p & HUC_FLAG_N)"}, {"BMI", "(c->p & HUC_FLAG_N)"},
    {"BVC", "!(c->p & HUC_FLAG_V)"}, {"BVS", "(c->p & HUC_FLAG_V)"},
    {"BCC", "!(c->p & HUC_FLAG_C)"}, {"BCS", "(c->p & HUC_FLAG_C)"},
    {"BNE", "!(c->p & HUC_FLAG_Z)"}, {"BEQ", "(c->p & HUC_FLAG_Z)"},
};

static const char *const STORE[][2] = {{"STA", "c->a"}, {"STX", "c->x"}, {"STY", "c->y"}, {"STZ", "0"}};

/* Block transfers: how the source and destination move per byte (n: bytes done). */
static const char *const BLOCK[][2] = {
    {"TII", "src++; dst++;"}, {"TDD", "src--; dst--;"}, {"TIN", "src++;"},
    {"TIA", "src++; dst = (uint16_t)(n & 1 ? dst - 1 : dst + 1);"},
    {"TAI", "dst++; src = (uint16_t)(n & 1 ? src - 1 : src + 1);"},
};

static const char *const SPECIAL[][12] = {
    {"BRK", "@F;", "push(c, @P >> 8);", "push(c, @P & 0xFF);", "push(c, c->p | HUC_FLAG_B);",
     "c->p = (uint8_t)((c->p & ~(HUC_FLAG_D | HUC_FLAG_T)) | HUC_FLAG_I);",
     "uint16_t lo = rd(c, 0xFFF6);", "lo |= rd(c, 0xFFF7) << 8;", "idle(c);", "@J lo;"},
    /* the PC pushed is the address of the target's high byte */
    {"JSR", "uint16_t lo = @F;", "idle(c);", "push(c, @P >> 8);", "push(c, @P & 0xFF);",
     "lo |= @F << 8;", "idle(c);", "@J lo;"},
    {"RTS", "@R;", "idle(c);", "uint16_t lo = pull(c);", "lo |= pull(c) << 8;", "idle(c);", "idle(c);",
     "@J (uint16_t)(lo + 1);"},
    {"RTI", "@R;", "idle(c);", "c->p = pull(c) & ~HUC_FLAG_B;", "uint16_t lo = pull(c);",
     "lo |= pull(c) << 8;", "idle(c);", "@J lo;"},
    {"BRA", "int8_t off = (int8_t)@F;", "idle(c);", "idle(c);", "@J (uint16_t)(@P + off);"},
    {"BSR", "int8_t off = (int8_t)@F;", "idle(c);", "push(c, (uint16_t)(@P - 1) >> 8);",
     "push(c, (uint16_t)(@P - 1) & 0xFF);", "idle(c);", "idle(c);", "idle(c);", "@J (uint16_t)(@P + off);"},
    {"ST0", "uint8_t v = @F;", "idle(c);", "wp(c, 0x1FE000, v);"},
    {"ST1", "uint8_t v = @F;", "idle(c);", "wp(c, 0x1FE002, v);"},
    {"ST2", "uint8_t v = @F;", "idle(c);", "wp(c, 0x1FE003, v);"},
    {"TMA", "uint8_t m = @F;", "idle(c);", "idle(c);", "c->a = op_TMA(c, m);"},
    {"TAM", "uint8_t m = @F;", "idle(c);", "idle(c);", "idle(c);", "op_TAM(c, m);"},
};

/* Lines that leave the effective address (a logical one) in `ea`; zero page
 * is $2000-$20FF. #..: TST's immediate first, in `imm`. */
static void ea(Lines *o, const char *mode) {
    if (mode[0] == '#') {
        lines_add(o, "uint8_t imm = @F;");
        mode = !strcmp(mode, "#ZP") ? "ZP" : !strcmp(mode, "#ZX") ? "ZPX" : !strcmp(mode, "#AB") ? "ABS" : "ABX";
    }
    if (!strcmp(mode, "ZP")) {
        lines_add(o, "uint16_t ea = 0x2000 | @F;");
        lines_add(o, "idle(c);");
    } else if (!strcmp(mode, "ZPX") || !strcmp(mode, "ZPY")) {
        lines_add(o, "uint16_t ea = 0x2000 | (uint8_t)(@F + c->%c);", mode[2] == 'X' ? 'x' : 'y');
        lines_add(o, "idle(c);");
    } else if (!strcmp(mode, "ABS") || !strcmp(mode, "ABX") || !strcmp(mode, "ABY") || !strcmp(mode, "AXI")) {
        lines_add(o, "uint16_t ea = @F;");
        lines_add(o, "ea |= @F << 8;");
        if (strcmp(mode, "ABS")) lines_add(o, "ea += c->%c;", mode[2] == 'Y' ? 'y' : 'x');
        lines_add(o, "idle(c);");
    } else if (!strcmp(mode, "IZX") || !strcmp(mode, "IZY") || !strcmp(mode, "ZIN")) {
        lines_add(o, "uint8_t zp = @F;");
        lines_add(o, "idle(c);");
        if (!strcmp(mode, "IZX")) lines_add(o, "zp += c->x;");
        lines_add(o, "uint16_t ea = rd(c, 0x2000 | zp);");
        lines_add(o, "ea |= rd(c, 0x2000 | (uint8_t)(zp + 1)) << 8;");
        lines_add(o, "idle(c);");
        if (!strcmp(mode, "IZY")) lines_add(o, "ea += c->y;");
    } else {
        fprintf(stderr, "huc6280: no addressing for %s\n", mode);
        exit(1);
    }
}

void huc6280_body(int op, Lines *o) {
    char mn[4], mode[4];
    huc6280_name(op, mn, mode);
    const char *const *row;
    o->n = 0;
    if ((row = FIND(SPECIAL, mn))) {
        for (int i = 1; i < 12 && row[i]; i++) lines_add(o, "%s", row[i]);
        return;
    }
    if ((row = FIND(BRANCH_COND, mn))) {
        lines_add(o, "int8_t off = (int8_t)@F;");
        lines_add(o, "if (%s) {", row[1]);
        lines_add(o, "    @R;");
        lines_add(o, "    idle(c);");
        lines_add(o, "    @B (uint16_t)(@P + off);");
        lines_add(o, "}");
        return;
    }
    if (!strcmp(mn, "BBR") || !strcmp(mn, "BBS")) {
        lines_add(o, "uint8_t zp = @F;");
        lines_add(o, "idle(c);");
        lines_add(o, "int8_t off = (int8_t)@F;");
        lines_add(o, "idle(c);");
        lines_add(o, "uint8_t v = rd(c, 0x2000 | zp);");
        lines_add(o, "if (%s(v & 0x%02X)) {", mn[2] == 'R' ? "!" : "", 1 << (op >> 4 & 7));
        lines_add(o, "    idle(c);");
        lines_add(o, "    idle(c);");
        lines_add(o, "    @B (uint16_t)(@P + off);");
        lines_add(o, "}");
        return;
    }
    if ((row = FIND(BLOCK, mn))) {
        lines_add(o, "@R;");
        lines_add(o, "idle(c);");
        lines_add(o, "push(c, c->y);");
        lines_add(o, "push(c, c->a);");
        lines_add(o, "push(c, c->x);");
        lines_add(o, "uint16_t src = @F;");
        lines_add(o, "src |= @F << 8;");
        lines_add(o, "uint16_t dst = @F;");
        lines_add(o, "dst |= @F << 8;");
        lines_add(o, "uint16_t len = @F;");
        lines_add(o, "len |= @F << 8;");  /* 0: 65,536 bytes */
        lines_add(o, "idle(c);");
        int alternate = strstr(row[1], "n & 1") != NULL;  /* TIA, TAI: the bytes done */
        if (alternate) lines_add(o, "unsigned n = 0;");
        lines_add(o, "do {");
        lines_add(o, "    idle(c);");
        lines_add(o, "    uint8_t v = rd(c, src);");
        lines_add(o, "    idle(c);");
        lines_add(o, "    wr(c, dst, v);");
        lines_add(o, "    idle(c);");
        lines_add(o, "    idle(c);");
        lines_add(o, "    %s", row[1]);
        if (alternate) lines_add(o, "    n++;");
        lines_add(o, "} while (--len);");
        lines_add(o, "idle(c);");
        /* The pulls read the stack, but X, A and Y keep their values: a
         * transfer over the stack page does not change them (MAME; Battle
         * Royale clears all of RAM with TAI). Mesen2 takes the bytes read. */
        lines_add(o, "pull(c);");
        lines_add(o, "pull(c);");
        lines_add(o, "pull(c);");
        return;
    }
    if (!strcmp(mn, "JMP")) {
        if (!strcmp(mode, "ABS")) {
            ea(o, mode);
            lines_add(o, "@J ea;");
            return;
        }
        if (!strcmp(mode, "IND")) {  /* no page wrap bug; an idle cycle before the pointer is read */
            lines_add(o, "uint16_t ea = @F;");
            lines_add(o, "ea |= @F << 8;");
            lines_add(o, "idle(c);");
        } else {
            ea(o, mode);
        }
        lines_add(o, "uint16_t lo = rd(c, ea);");
        lines_add(o, "lo |= rd(c, (uint16_t)(ea + 1)) << 8;");
        lines_add(o, "idle(c);");
        lines_add(o, "@J lo;");
        return;
    }
    if (!strcmp(mode, "IMP")) {
        lines_add(o, "@R;");
        lines_add(o, "%s", FIND(IMPLIED, mn)[1]);
        return;
    }
    if (!strcmp(mode, "ACC")) {
        lines_add(o, "@R;");
        lines_add(o, "c->a = op_%s(c, c->a);", mn);
        return;
    }
    if (!strcmp(mn, "TST")) {
        ea(o, mode);
        lines_add(o, "idle(c);");
        lines_add(o, "uint8_t v = rd(c, ea);");
        lines_add(o, "idle(c);");
        lines_add(o, "op_TST(c, imm, v);");
        return;
    }
    if ((row = FIND(STORE, mn))) {
        ea(o, mode);
        lines_add(o, "wr(c, ea, %s);", row[1]);
        return;
    }
    if (is(mn, "ASL LSR ROL ROR INC DEC TSB TRB RMB SMB")) {
        ea(o, mode);
        lines_add(o, "uint8_t v = rd(c, ea);");
        lines_add(o, "idle(c);");
        if (mn[1] == 'M') {
            lines_add(o, "idle(c);");
            lines_add(o, "v %s 0x%02X;", mn[0] == 'R' ? "&= (uint8_t)~" : "|=", 1 << (op >> 4 & 7));
            lines_add(o, "wr(c, ea, v);");
        } else {
            lines_add(o, "wr(c, ea, op_%s(c, v));", mn);
        }
        return;
    }
    if (is(mn, "LDA LDX LDY AND ORA EOR ADC SBC CMP CPX CPY BIT")) {
        if (!strcmp(mode, "IMM")) {
            lines_add(o, "uint8_t v = @F;");
        } else {
            ea(o, mode);
            lines_add(o, "uint8_t v = rd(c, ea);");
        }
        if (is(mn, "AND ORA EOR")) {  /* T: the operation on the zero page byte at X, A untouched */
            char op_c = mn[0] == 'A' ? '&' : mn[0] == 'O' ? '|' : '^';
            lines_add(o, "if (c->t) {");
            lines_add(o, "    uint8_t m = rd(c, 0x2000 | c->x);");
            lines_add(o, "    idle(c);");
            lines_add(o, "    m %c= v;", op_c);
            lines_add(o, "    nz(c, m);");
            lines_add(o, "    wr(c, 0x2000 | c->x, m);");
            lines_add(o, "} else {");
            lines_add(o, "    c->a %c= v;", op_c);
            lines_add(o, "    nz(c, c->a);");
            lines_add(o, "}");
        } else if (!strcmp(mn, "ADC")) {
            lines_add(o, "uint8_t src = c->a;");
            lines_add(o, "if (c->t) {");
            lines_add(o, "    src = rd(c, 0x2000 | c->x);");
            lines_add(o, "    idle(c);");
            lines_add(o, "}");
            lines_add(o, "if (c->p & HUC_FLAG_D) {");  /* decimal: one more cycle */
            lines_add(o, "    if (c->t) idle(c);");
            lines_add(o, "    else @R;");
            lines_add(o, "}");
            lines_add(o, "uint8_t r = op_ADC(c, src, v);");
            lines_add(o, "if (c->t) wr(c, 0x2000 | c->x, r);");
            lines_add(o, "else c->a = r;");
        } else if (!strcmp(mn, "SBC")) {  /* T does not apply, only to the decimal cycle */
            lines_add(o, "if (c->p & HUC_FLAG_D) {");
            lines_add(o, "    if (c->t) idle(c);");
            lines_add(o, "    else @R;");
            lines_add(o, "}");
            lines_add(o, "c->a = op_SBC(c, v);");
        } else if (mn[0] == 'L') {
            lines_add(o, "c->%c = v;", mn[2] + 'a' - 'A');
            lines_add(o, "nz(c, v);");
        } else if (mn[0] == 'C') {
            lines_add(o, "compare(c, c->%c, v);", mn[2] == 'P' ? 'a' : mn[2] + 'a' - 'A');
        } else {
            lines_add(o, "op_BIT(c, v);");
        }
        return;
    }
    fprintf(stderr, "huc6280: no C template for $%02X %s %s\n", op, mn, mode);
    exit(1);
}

void huc6280_cpu_switch(Buf *o) {
    bprintf(o, "/* generated by huc6280_gen from cpu/huc6280/huc6280.c; do not edit */\n");
    for (int i = 0; i < 256; i++) {
        Lines l;
        char mn[4], mode[4];
        huc6280_body(i, &l);
        huc6280_name(i, mn, mode);
        bprintf(o, "case 0x%02X: { /* %s %s */\n", i, mn, mode);
        for (int k = 0; k < l.n; k++)
            if (*l.s[k]) template_plain(o, "    ", l.s[k]);
        bprintf(o, "} break;\n");
    }
}
