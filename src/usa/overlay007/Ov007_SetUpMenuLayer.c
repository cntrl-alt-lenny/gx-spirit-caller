#include "../game/ov007_core.h"

int Ov007_SetUpMenuLayer(EffectMenu *menu) {
    volatile u16 *control = &REG_DB_BG3CNT;

    *control = (*control & ~BGCNT_PRIORITY) | 2;
    *control = (*control & BGCNT_KEEP) | BG_TILES(1) | BG_MAP(2) | BG_MAP(4);
    *(int *)((char *)control + 0xe) = 0;    /* REG_DB_BG3OFS */
    Text_InitArea(&menu->text, 32, 24);
    Text_WriteMap(&menu->text, G2S_GetBG3ScrPtr(), 0, 15);
    GXS_LoadBGPltt(gTextPalette, 15 * PALETTE_SIZE, PALETTE_SIZE);
    return 1;
}
