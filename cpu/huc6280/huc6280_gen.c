/* huc6280_gen OUT.inc: the interpreter's opcode switch (huc6280_cpu.c),
 * from the instruction templates (huc6280.c). Build-time tool. */
#include <stdio.h>

#include "huc6280.h"

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "usage: huc6280_gen OUT.inc\n");
        return 2;
    }
    Buf o = {0};
    huc6280_cpu_switch(&o);
    buf_write_file(argv[1], &o);
    return 0;
}
