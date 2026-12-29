#include "../game/ov006_core.h"

int Ov006_DrawLimitName(ListPage *page) {
    char *tiles = G2S_GetBG3CharPtr();

    MIi_CpuClearFast(0, tiles + TEXT_TILES(0, 0), MAP_AT(0, 4) * TILE_SIZE);
    Text_SetWidthModeForLanguage(gSave.language);
    Text_SetSpaceWidth(&page->text, 5);
    {
        char *name = GameText_Get(page->list + TEXT_LIMIT_LISTS);

        Text_Draw(&page->text, name, tiles + TEXT_TILES(0, 0),
            165 - Text_GetWidthWithSpaces(name, 12, 5) / 2, 12, 12);
    }
    Text_SetSpaceWidth(&page->text, -1);
    return 1;
}
