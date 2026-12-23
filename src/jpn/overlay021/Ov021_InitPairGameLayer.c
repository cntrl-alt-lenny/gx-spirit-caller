#include "../game/ov021_core.h"

/* Sets up BG3 of the main engine: the name of a card at the bottom, two tiles high from tile 5,
 * and the score at the top, three tiles high from tile 0x45. */
int Ov021_InitPairGameLayer(PairGame *game) {
    volatile u16 *control = &REG_BG3CNT;

    *control &= ~BGCNT_PRIORITY;
    *control = (*control & BGCNT_KEEP) | (BG_MAP(6) | BG_TILES(1));
    REG_BG3OFS = 0;
    MIi_CpuClearFast(0, G2_GetBG3ScrPtr(), MAP_SIZE);
    GX_LoadBGPltt(data_020b4634, 1 * PALETTE_SIZE, PALETTE_SIZE);
    func_02001cec(&game->text, 32, 2);
    func_02001d48(data_02104e6c.language);
    func_02001e74(&game->text, G2_GetBG3ScrPtr() + MAP_AT(0, 22), 5, 1);
    func_02001cec(&game->text, 32, 3);
    func_02001d48(data_02104e6c.language);
    func_02001e74(&game->text, G2_GetBG3ScrPtr(), 0x45, 1);
    return 1;
}
