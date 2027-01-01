#include "game/hw_registers.h"

int G2_GetBG0CharPtr(void) {
    int screen = (REG_BG0CNT & 0x3c) >> 2;
    int base = ((REG_DISPCNT & 0x07000000) >> 24) << 16;
    return 0x06000000 + base + (screen << 14);
}
