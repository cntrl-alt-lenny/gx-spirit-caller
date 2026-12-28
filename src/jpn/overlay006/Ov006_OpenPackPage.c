#include "../game/ov006_core.h"
#include "../game/script_lists.h"

extern const u32 gPackPageListScript[];      /* the scripts */

int Ov006_OpenPackPage(PackPage *page) {
    page->ready = 0;
    if (page->keepsPlace != 0) {
        PACK_PAGE_MEMORY->page.place = PACK_PAGE_MEMORY->place.place;
        PACK_PAGE_MEMORY->page.places[0].row = PACK_PAGE_MEMORY->place.places[0].row;
        PACK_PAGE_MEMORY->page.places[0].first = PACK_PAGE_MEMORY->place.places[0].first;
        PACK_PAGE_MEMORY->page.places[0].count = PACK_PAGE_MEMORY->place.places[0].count;
        PACK_PAGE_MEMORY->page.places[0].flags = PACK_PAGE_MEMORY->place.places[0].flags;
    } else {
        page->place = 0;
        page->places[0].row = 0;
        page->places[0].first = 0;
        page->places[0].count = PACK_PAGE_MEMORY->page.rowCount;
        page->places[0].scrolls = page->places[0].count > PACK_ROWS ? 1 : 0;
    }
    if (page->frame == 0) {
        page->frame = Script_Open(gPackPageFrameScript.words);
        Script_Start(page->frame);
    }
    if (page->list == 0) {
        page->list = Script_Open(gPackPageListScript);
        Script_Start(page->list);
    }
    Ov006_UpdatePackBackground(page);
    Ov006_LoadPackBackground(page);
    Ov006_UpdatePackButtons(page);
    Ov006_SetUpPackScrollBar(page);
    Ov006_InitPackText(page);
    Ov006_DrawPackPageTitle(page);
    Ov006_DrawPackNames(page);
    return 1;
}
