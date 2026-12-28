#include "../game/scene2d.h"

#define SUB_BG_BASE 0x06200000

unsigned short *G2S_GetBG1ScrPtr(void) {
    return (unsigned short *)((((REG_DB_BG1CNT & 0x1f00) >> 8) << 11) + SUB_BG_BASE);
}
