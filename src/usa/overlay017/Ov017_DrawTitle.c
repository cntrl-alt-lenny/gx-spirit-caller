#include "../game/ov017_core.h"

/* Draws the player's title on the upper screen. A long one begins further to the left. */
void Ov017_DrawTitle(ClosetPlayer *player) {
    int x;
    int space;
    char *text;

    MIi_CpuClearFast(0, G2_GetBG1CharPtr() + TITLE_TILE * TILE_SIZE, TITLE_COLUMNS * 2 * TILE_SIZE);
    x = 0;
    func_02001cec(&data_02102bb0, TITLE_COLUMNS, 2);
    space = 144 - func_02005488(func_0202c06c(player->title + TEXT_TITLES), 12);
    if (space >= 20) {
        x += 20;
    } else {
        x += space;
        x -= 2;
    }
    text = func_0202c06c(player->title + TEXT_TITLES);
    func_0200506c(&data_02102bb0, text, G2_GetBG1CharPtr() + TITLE_TILE * TILE_SIZE, x + 6, 1, 12);
}
