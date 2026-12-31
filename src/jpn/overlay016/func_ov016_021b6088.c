#include "../game/ov016_core.h"

/* Builds the upper screen of the roster and counts the friends. Ov016_UpdateRoster loads the lower
 * screen. */
int Ov016_OpenRoster(Roster *roster) {
    FriendMenuData *data = &gOv016_SceneState;
    char *text;
    char *tiles;

    MIi_CpuClearFast(0, &gOv016_Roster, sizeof(gOv016_Roster));
    roster->cursor = 0;
    roster->cursorCopy = 0;
    MIi_CpuClearFast(0, G2_GetBG0CharPtr() + 2 * TILE_SIZE, SCREEN_TITLE_COLUMNS * 2 * TILE_SIZE);
    Text_InitArea(&gTextState, SCREEN_TITLE_COLUMNS, 2);
    text = GameText_Get(TEXT_ROSTER);
    tiles = G2_GetBG0CharPtr();
    Text_DrawWithOutline(&gTextState, text, tiles + 2 * TILE_SIZE,
        (SCREEN_TITLE_COLUMNS * 8 - Text_GetWidth(GameText_Get(TEXT_ROSTER), 12)) / 2 + 1, 2, 12);

    for (roster->count = 0; roster->count < MAX_FRIENDS; roster->count++) {
        if (data->friends[roster->count].isUsed == 0) {
            break;
        }
    }
    Ov016_SetScrollBar(roster);
    REG_BG1OFS = 0x160;             /* the texts slide in from there */
    REG_BG2OFS = 0x160;
    SHOW_FRIEND(0);
    Ov016_InitFriendInfo(&gOv016_FriendInfo);
    return 1;
}
