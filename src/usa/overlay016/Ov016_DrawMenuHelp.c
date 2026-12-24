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
    func_02001cec(&data_02102bb0, HELP_COLUMNS, HELP_ROWS);
    text = func_0202c06c(menu->choice + TEXT_MENU_HELP);
    func_02004f3c(&data_02102bb0, text, G2_GetBG1CharPtr() + HELP_TILE * TILE_SIZE, 2, 2, 12);
}
