#include "../game/ov006_core.h"

int Ov006_DrawRecipeMenuTitle(RecipePage *page) {
    char *tiles = G2S_GetBG3CharPtr();
    char *title;

    Text_InitArea(&page->text, 13, 3);
    Text_SetWidthModeForLanguage(gSave.language);
    Text_SetSpaceWidth(&page->text, 5);
    title = GameText_Get(TEXT_DECK_MENU);
    Text_Draw(&page->text, title, tiles + DECK_MENU_TITLE_TILE * TILE_SIZE,
        51 - Text_GetWidthWithSpaces(title, 12, 5) / 2, 5, 12);
    Text_SetSpaceWidth(&page->text, -1);
    return 1;
}
