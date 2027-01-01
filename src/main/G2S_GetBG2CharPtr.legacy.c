#include "game/hw_registers.h"

typedef unsigned short u16;
typedef unsigned int u32;

int G2S_GetBG2CharPtr(void) {
    int mode = REG_DB_DISPCNT & 7;
    u16 v = REG_DB_BG2CNT;
    if (mode < 5 || !(v & 0x80)) {
        return ((((u32)(v & 0x3c)) >> 2) << 14) + 0x06200000;
    }
    return 0;
}
