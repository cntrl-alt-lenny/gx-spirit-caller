#include "../game/ov006_core.h"

extern const u32 gRecipeMenuScript[];      /* the scripts */

int Ov006_OpenRecipeMenu(RecipePage *page) {
    page->ready = 0;
    page->toList = 0;
    if (page->frame == 0) {
        page->frame = Script_Open(gRecipeFrameScript);
        Script_Start(page->frame);
    }
    if (page->cards != 0) {
        Script_Close(page->cards);
        page->cards = 0;
    }
    if (page->list != 0) {
        Script_Close(page->list);
        page->list = 0;
    }
    if (page->menu == 0) {
        page->menu = Script_Open(gRecipeMenuScript);
        Script_Start(page->menu);
    }
    Ov006_UpdateRecipeBackground(page);
    Ov006_UpdateRecipeMenuButtons(page);
    Ov006_InitRecipeMenuText(page);
    Ov006_DrawRecipeMenuTitle(page);
    Ov006_DrawRecipeMenuDeckName(page);
    return 1;
}
