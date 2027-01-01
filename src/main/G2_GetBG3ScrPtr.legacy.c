#include "game/hw_registers.h"

typedef unsigned short u16;
typedef unsigned int u32;

int G2_GetBG3ScrPtr(void) {
    u32 mode = REG_DISPCNT & 7;
    u16 v = REG_BG3CNT;
    int base = ((REG_DISPCNT & 0x38000000) >> 27) << 16;
    u32 sz = (u32)(v & 0x1f00) >> 8;
    switch (mode) {
    case 0:
    case 1:
    case 2:
        return base + 0x06000000 + (sz << 11);
    case 3:
    case 4:
    case 5:
        if (v & 0x80) {
            return (sz << 14) + 0x06000000;
        } else {
            return base + 0x06000000 + (sz << 11);
        }
    case 6:
        return 0;
    default:
        return 0;
    }
}
