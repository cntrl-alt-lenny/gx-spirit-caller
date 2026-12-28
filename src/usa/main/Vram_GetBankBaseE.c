#include "../game/scene2d.h"

void *Vram_GetBankBaseE(void) {
    return (void *)((((REG_DB_BG1CNT & BG_TILES(15)) >> 2) << 14) + 0x06200000);
}
