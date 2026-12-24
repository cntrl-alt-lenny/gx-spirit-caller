#include "../game/ov007_core.h"

int Ov007_SetUpMenuLayer(EffectMenu *menu) {
    volatile u16 *control = &REG_DB_BG3CNT;

    *control = (*control & ~BGCNT_PRIORITY) | 2;
    *control = (*control & BGCNT_KEEP) | BG_TILES(1) | BG_MAP(2) | BG_MAP(4);
    *(int *)((char *)control + 0xe) = 0;    /* REG_DB_BG3OFS */
    func_02001cec(&menu->text, 32, 24);
    func_02001e74(&menu->text, G2S_GetBG3ScrPtr(), 0, 15);
    GXS_LoadBGPltt(data_020b4634, 15 * PALETTE_SIZE, PALETTE_SIZE);
    return 1;
}
