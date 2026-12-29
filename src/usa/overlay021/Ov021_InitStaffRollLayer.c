#include "../game/ov021_core.h"

/* Sets up BG3 of the sub engine: 30 by 32 tiles of text from tile 2, with palette 1. The layer
 * starts 8 pixels to the right, so that there is a tile free on each side. */
int Ov021_InitStaffRollLayer(StaffRoll *roll) {
    volatile u16 *control = &REG_DB_BG3CNT;

    *control &= ~BGCNT_PRIORITY;
    *control = (*control & BGCNT_KEEP) | (BG_MAP(6) | BG_TILES(1));
    REG_DB_BG3OFS = (0x1ff0000 & (-roll->scroll << 16)) | 0x1f8;
    MIi_CpuClearFast(0, G2S_GetBG3ScrPtr(), MAP_SIZE);
    GXS_LoadBGPltt(gTextPalette, 1 * PALETTE_SIZE, PALETTE_SIZE);
    Text_InitArea(&roll->text, 30, 32);
    Text_SetWidthModeForLanguage(LANGUAGE_JAPANESE);
    Text_WriteMap(&roll->text, G2S_GetBG3ScrPtr(), 2, 1);
    return 1;
}
