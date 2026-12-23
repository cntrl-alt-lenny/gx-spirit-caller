#include "game/ov017_core.h"

/* Draws the player's title on the upper screen. A long one begins further to the left. */
void Ov017_DrawTitle(ClosetPlayer *player) {
    int x;
    int space;
    char *text;

    MIi_CpuClearFast(0, G2_GetBG1CharPtr() + TITLE_TILE * TILE_SIZE, TITLE_COLUMNS * 2 * TILE_SIZE);
    x = 0;
    func_02001d0c(&data_02102c90, TITLE_COLUMNS, 2);
    space = 144 - func_020054a4(func_0202c0c0(player->title + TEXT_TITLES), 12);
    if (space >= 20) {
        x += 20;
    } else {
        x += space;
        x -= 2;
    }
    text = func_0202c0c0(player->title + TEXT_TITLES);
    func_02005088(&data_02102c90, text, G2_GetBG1CharPtr() + TITLE_TILE * TILE_SIZE, x + 6, 1, 12);
}
