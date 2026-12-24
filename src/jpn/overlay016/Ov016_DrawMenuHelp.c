#include "../game/ov016_core.h"

/* Explains the choice on the upper screen, if it is a new one. */
void Ov016_DrawMenuHelp(FriendMenu *menu) {
    char *text;

    if (menu->shownChoice == menu->choice) {
        return;
    }
    menu->shownChoice = menu->choice;
    MIi_CpuClearFast(0, G2_GetBG1CharPtr() + HELP_TILE * TILE_SIZE,
        HELP_COLUMNS * HELP_ROWS * TILE_SIZE);
    Text_InitArea(&gTextState, HELP_COLUMNS, HELP_ROWS);
    text = GameText_Get(menu->choice + TEXT_MENU_HELP);
    Text_Draw(&gTextState, text, G2_GetBG1CharPtr() + HELP_TILE * TILE_SIZE, 2, 2, 12);
}
