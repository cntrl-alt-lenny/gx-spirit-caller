#include "../game/ov016_core.h"

#define NUMBER_TILES(n) ((char *)(SUB_OBJ_TILES + (((n) + NUMBERS_TILE) << 7)))

/* Draws the name and the three numbers of a friend into the tiles of a row. There are tiles for
 * eight rows, so that the ones above and below the screen are ready. */
void Ov016_DrawRosterRow(Roster *roster, Friend *friend, int slot, char *buffer, char *name) {
    u32 number;

    Text_SetWidthModeForLanguage(friend->nameLanguage);
    strcpy(name, friend->name);
    Ov016_DrawSpriteText((u16)(slot * NAME_TILES + NAMES_TILE), buffer, name,
        sizeof(gOv016_TextBuffer));
    Text_SetWidthModeForLanguage(gSave.language);
    number = friend->wins;
    if (number > 99) {
        number = 99;
    }
    Ov016_DrawNumber(NUMBER_TILES(slot * 3), number);
    number = friend->losses;
    if (number > 99) {
        number = 99;
    }
    Ov016_DrawNumber(NUMBER_TILES(slot * 3 + 1), number);
    number = friend->draws;
    if (number > 99) {
        number = 99;
    }
    Ov016_DrawNumber(NUMBER_TILES(slot * 3 + 2), number);
}
