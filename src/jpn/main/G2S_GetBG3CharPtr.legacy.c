#include "../game/scene2d.h"

#define SUB_BG_BASE 0x06200000

void *G2S_GetBG3CharPtr(void) {
    unsigned int dispcnt = REG_DB_DISPCNT;
    unsigned int bg3cnt = REG_DB_BG3CNT;
    int mode = dispcnt & 7;

    if (mode < 3 || (mode < 6 && !(bg3cnt & 0x80))) {
        return (void *)((((bg3cnt & 0x3c) >> 2) << 14) + SUB_BG_BASE);
    }
    return 0;
}
