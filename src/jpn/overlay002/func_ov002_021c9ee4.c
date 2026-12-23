#include "ov002_core.h"

extern int func_ov002_021b3dec(int, int, int);
extern int func_ov002_021b3ef8(int, int, int, int);
extern int func_ov002_021bad9c(int, int, int);
extern int func_ov002_021baf88(int);
extern char data_ov002_022cf1a8[];

int func_ov002_021c9ee4(int arg0) {
    if (((*(unsigned int *)(data_ov002_022cf1a8 + ((arg0 & 1) * 0x868)) >> 0x15) & 1) != 0) {
        return 0;
    }
    if (func_ov002_021b3dec(arg0, 0xB, 0x12D2) != 0) {
        return 0;
    }
    if (func_ov002_021b3dec(arg0, 0xB, 0x12DE) != 0) {
        return 0;
    }
    if (func_ov002_021b3dec(arg0, 0xB, 0x1710) != 0) {
        return 0;
    }
    if (func_ov002_021b3dec(arg0, 0xB, 0x1973) != 0) {
        return 0;
    }
    if (func_ov002_021bad9c(arg0, 0x13FF, -1) != 0) {
        return 0;
    }
    if (func_ov002_021baf88(0x12B1) != 0) {
        return 0;
    }
    if (func_ov002_021b3ef8(arg0, 0xB, 0x1679, 1) == 0) {
        return 1;
    }
    return 0;
}
