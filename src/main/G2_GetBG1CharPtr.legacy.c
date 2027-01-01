#include "game/hw_registers.h"

typedef unsigned int u32;

static inline u32 GetCharOffset(void) {
    return (REG_DISPCNT & 0x07000000) >> 24;
}

int G2_GetBG1CharPtr(void) {
    int cnt = REG_BG1CNT;
    return 0x06000000 + GetCharOffset() * 0x10000 + ((cnt & 0x3c) >> 2) * 0x4000;
}
