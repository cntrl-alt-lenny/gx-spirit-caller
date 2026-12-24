#include "../game/ov019_core.h"

#define NUMBER_TILES(n) ((char *)(SUB_OBJ_TILES + (((n) + NUMBERS_TILE) << 7)))
#define UP_TO_99(n) ((n) > 99 ? 99 : (n))

/* Draws the name and the three numbers of a duelist into the tiles of a row. There are tiles for
 * eight rows, so that the ones above and below the screen are ready. */
void Ov019_DrawListRow(DuelistList *list, int duelist, int slot) {
    char *name;

    /* Some names are too long for the row in some languages. */
    switch (duelist) {
    case DUELIST_CROWLER:
        if (gSave.language == LANGUAGE_FRENCH
            || gSave.language == LANGUAGE_ITALIAN) {
            name = GameText_Get(duelist + TEXT_SHORT_DUELISTS);
        } else {
            name = GameText_Get(duelist + TEXT_DUELISTS);
        }
        break;
    case DUELIST_HASSLEBERRY:
    case DUELIST_BANNER:
        if (gSave.language != LANGUAGE_JAPANESE) {
            name = GameText_Get(duelist + TEXT_SHORT_DUELISTS);
            break;
        }
    default:
        name = GameText_Get(duelist + TEXT_DUELISTS);
        break;
    }
    Ov019_DrawSpriteText((u16)(slot * NAME_TILES + NAMES_TILE), gOv019_TextBuffer, name,
        sizeof(gOv019_TextBuffer));
    Ov019_DrawNumber(NUMBER_TILES(slot * 3), UP_TO_99(Duelist_GetRecord(duelist, RECORD_WINS)));
    Ov019_DrawNumber(NUMBER_TILES(slot * 3 + 1),
        UP_TO_99(Duelist_GetRecord(duelist, RECORD_LOSSES)));
    Ov019_DrawNumber(NUMBER_TILES(slot * 3 + 2),
        UP_TO_99(Duelist_GetRecord(duelist, RECORD_DRAWS)));
}
