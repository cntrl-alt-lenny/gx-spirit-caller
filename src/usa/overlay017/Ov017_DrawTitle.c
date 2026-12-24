#include "../game/ov017_core.h"

/* Draws the player's title on the upper screen. A long one begins further to the left. */
void Ov017_DrawTitle(ClosetPlayer *player) {
    int x;
    int space;
    char *text;

    MIi_CpuClearFast(0, G2_GetBG1CharPtr() + TITLE_TILE * TILE_SIZE, TITLE_COLUMNS * 2 * TILE_SIZE);
    x = 0;
    Text_InitArea(&gTextState, TITLE_COLUMNS, 2);
    space = 144 - Text_GetWidth(GameText_Get(player->title + TEXT_TITLES), 12);
    if (space >= 20) {
        x += 20;
    } else {
        x += space;
        x -= 2;
    }
    text = GameText_Get(player->title + TEXT_TITLES);
    Text_DrawWithOutline(&gTextState, text, G2_GetBG1CharPtr() + TITLE_TILE * TILE_SIZE, x + 6, 1, 12);
}
