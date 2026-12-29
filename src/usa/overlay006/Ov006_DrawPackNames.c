#include "../game/ov006_core.h"

int Ov006_DrawPackNames(PackPage *page) {
    char *tiles;
    ListPlace *place;
    int i;
    int y;

    tiles = G2S_GetBG3CharPtr();
    place = &page->places[page->place];
    MIi_CpuClearFast(0, tiles + PACK_NAMES_TILE * TILE_SIZE, MAP_COLUMNS * 18 * TILE_SIZE);
    Text_InitArea(&page->text, MAP_COLUMNS, 18);
    Text_SetWidthModeForLanguage(gSave.language);
    for (i = 0, y = 12; i < PACK_ROWS; i++, y += PACK_ROW_HEIGHT) {
        int row = place->first + i;
        char *name;

        if (row < 0) {
            continue;
        }
        if (row >= place->count) {
            continue;
        }
        if (page->rows[row].id == 0) {
            name = GameText_Get(TEXT_ALL_CARDS);
        } else {
            name = PackText_GetName(page->rows[row].id);
        }
        Text_SetSpaceWidth(&page->text, 5);
        if (Text_GetWidthWithSpaces(name, 12, 5) >= 168) {
            Text_SetSpaceWidth(&page->text, 4);
        }
        Text_Draw(&page->text, name, tiles + PACK_NAMES_TILE * TILE_SIZE, 19, y, 12);
        Text_SetSpaceWidth(&page->text, -1);
    }
    return 1;
}
