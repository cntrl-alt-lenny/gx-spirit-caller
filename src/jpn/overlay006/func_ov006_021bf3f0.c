#include "../game/ov006_core.h"

int Ov006_DrawListPackName(ListPage *page) {
    char *tiles = G2S_GetBG3CharPtr();
    char *name;
    int width;

    MIi_CpuClearFast(0, tiles + TEXT_TILES(0, 0), MAP_AT(0, 4) * TILE_SIZE);
    Text_SetWidthModeForLanguage(gSave.language);
    Text_SetSpaceWidth(&page->text, 5);
    if (gOv006_CardStore.shownNumber == 0) {
        name = GameText_Get(TEXT_ALL_CARDS);
    } else {
        name = PackText_GetName(gOv006_CardStore.shownNumber);
    }
    width = Text_GetWidthWithSpaces(name, 12, 5);
    if (width >= 168) {
        Text_SetSpaceWidth(&page->text, 4);
        width = Text_GetWidthWithSpaces(name, 12, 4);
    }
    Text_Draw(&page->text, name, tiles + TEXT_TILES(0, 0), 165 - width / 2, 12, 12);
    Text_SetSpaceWidth(&page->text, -1);
    return 1;
}
