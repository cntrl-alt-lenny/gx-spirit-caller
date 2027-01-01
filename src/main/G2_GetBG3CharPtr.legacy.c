#include "game/hw_registers.h"

typedef unsigned short u16;
typedef unsigned int u32;

int G2_GetBG3CharPtr(void) {
    int mode = REG_DISPCNT & 7;
    u16 v = REG_BG3CNT;

    if (mode < 3 || (mode < 6 && !(v & 0x80))) {
        return (((REG_DISPCNT & 0x07000000) >> 24) << 16) + 0x06000000 +
            ((((u32)(v & 0x3c)) >> 2) << 14);
    }
    return 0;
}
