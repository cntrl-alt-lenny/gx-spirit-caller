#include "ov004_wifi.h"

typedef void (*LoadFunc)(const void *src, unsigned long offset, unsigned long size);

extern const char data_ov004_0220a640[];
extern const char *data_ov004_0220a5f0[];

void func_ov004_021e3ed8(void) {
    data_ov004_02293b14 = func_ov004_021ff9a0(0xc0, 4);
    func_ov004_021e3b10(data_ov004_0220a640, GX_LoadBG1Char);

    switch (func_ov004_021e78b8()) {
    case 0:
        func_ov004_021e3b10(data_ov004_0220a5f0[0], GX_LoadBG1Scr);
        break;
    case 1:
        func_ov004_021e3b10(data_ov004_0220a5f0[1], GX_LoadBG1Scr);
        break;
    }
}
