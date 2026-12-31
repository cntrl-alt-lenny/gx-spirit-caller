#include "../game/ov016_core.h"

#define TEXT_AREA_WIDTH 144

/* A digit as a wide Japanese letter in Shift JIS, whose two bytes are 0x82 and 0x4f + the digit. */
#define WIDE_DIGIT(digit) ((((digit) - '0' + 0x4f) << 8) | 0x82)

/* Draws the name of the friend, the deck, the title and the two levels. A long text begins further
 * to the left. What is not known shows text 0, "?". */
void Ov016_DrawFriendInfo(FriendInfo *info, Friend *friend) {
    u16 wide[16];
    u8 levelDigits[16], wifiDigits[16];
    int j, i, titleWidth, titleX, width, deckX;
    char *tiles;
    u16 *wifiLevel, *level;
    char *title, *deck, *name;

    Text_SetWidthModeForLanguage(friend->nameLanguage);
    Text_InitArea(&gTextState, INFO_NAME_COLUMNS, 2);
    if (friend->name[0] == 0) {
        name = GameText_Get(0);
    } else {
        name = friend->name;
    }
    MIi_CpuClearFast(0, G2_GetBG1CharPtr() + INFO_NAME_TILE * TILE_SIZE,
        INFO_NAME_COLUMNS * 2 * TILE_SIZE);
    tiles = G2_GetBG1CharPtr();
    Text_DrawWithOutline(&gTextState, name, tiles + INFO_NAME_TILE * TILE_SIZE, 2, 1, 12);

    deckX = 0;
    Text_SetWidthModeForLanguage(friend->deckNameLanguage);
    Text_InitArea(&gTextState, INFO_COLUMNS, 2);
    if (friend->deckName[0]) {
        deck = friend->deckName;
    } else {
        deck = GameText_Get(0);
    }
    width = Text_GetWidth(deck, 12);
    if (TEXT_AREA_WIDTH - width >= 20) {
        deckX += 20;
    } else {
        deckX += TEXT_AREA_WIDTH - 2 - width;
    }
    MIi_CpuClearFast(0, G2_GetBG1CharPtr() + INFO_DECK_TILE * TILE_SIZE,
        INFO_COLUMNS * 2 * TILE_SIZE);
    tiles = G2_GetBG1CharPtr();
    Text_DrawWithOutline(&gTextState, deck, tiles + INFO_DECK_TILE * TILE_SIZE, deckX + 6, 1, 12);

    titleX = 0;
    Text_SetWidthModeForLanguage(gSave.language);
    Text_InitArea(&gTextState, INFO_COLUMNS, 2);
    if (friend->looks) {
        title = GameText_Get(info->title + TEXT_TITLES);
    } else {
        title = GameText_Get(0);
    }
    titleWidth = Text_GetWidth(title, 12);
    if (TEXT_AREA_WIDTH - titleWidth >= 20) {
        titleX += 20;
    } else {
        titleX += TEXT_AREA_WIDTH - 2 - titleWidth;
    }
    MIi_CpuClearFast(0, G2_GetBG1CharPtr() + INFO_TITLE_TILE * TILE_SIZE,
        INFO_COLUMNS * 2 * TILE_SIZE);
    tiles = G2_GetBG1CharPtr();
    Text_DrawWithOutline(&gTextState, title, tiles + INFO_TITLE_TILE * TILE_SIZE, titleX + 6, 1, 12);

    Text_SetWidthModeForLanguage(LANGUAGE_JAPANESE);
    Text_InitArea(&gTextState, INFO_LEVEL_COLUMNS, 2);
    MIi_CpuClearFast(0, G2_GetBG1CharPtr() + INFO_LEVEL_TILE * TILE_SIZE,
        INFO_LEVEL_COLUMNS * 2 * TILE_SIZE);
    if (!friend->looks) {
        level = (u16 *)GameText_Get(0);
    } else {
        i = 0;
        sprintf((char *)levelDigits, gOv016_NumberFormat, friend->level);
        while (levelDigits[i]) {
            wide[i] = WIDE_DIGIT(levelDigits[i]);
            i++;
        }
        wide[i] = 0;
        level = wide;
    }
    width = Text_GetWidth((char *)level, 12);
    tiles = G2_GetBG1CharPtr();
    Text_DrawWithOutline(&gTextState, (char *)level, tiles + INFO_LEVEL_TILE * TILE_SIZE,
        (INFO_LEVEL_COLUMNS * 8 - width) / 2, 3, 12);

    Text_InitArea(&gTextState, INFO_LEVEL_COLUMNS, 2);
    MIi_CpuClearFast(0, G2_GetBG1CharPtr() + INFO_WIFI_TILE * TILE_SIZE,
        INFO_LEVEL_COLUMNS * 2 * TILE_SIZE);
    if (!friend->looks) {
        wifiLevel = (u16 *)GameText_Get(0);
    } else {
        j = 0;
        sprintf((char *)wifiDigits, gOv016_NumberFormat, friend->wifiLevel);
        while (wifiDigits[j]) {
            wide[j] = WIDE_DIGIT(wifiDigits[j]);
            j++;
        }
        wide[j] = 0;
        wifiLevel = wide;
    }
    width = Text_GetWidth((char *)wifiLevel, 12);
    tiles = G2_GetBG1CharPtr();
    Text_DrawWithOutline(&gTextState, (char *)wifiLevel, tiles + INFO_WIFI_TILE * TILE_SIZE,
        (INFO_LEVEL_COLUMNS * 8 - width) / 2, 3, 12);
    Text_SetWidthModeForLanguage(gSave.language);
}
