#include "../game/ov006_core.h"

enum { STEP_START, STEP_LIST, STEP_CLOSE, STEP_DONE };
/* Bits of shared value 0. */
enum { SIGNAL_CLOSE = 1, SIGNAL_ALL_CARDS = 0x40 };

/* Returns 1 when the page is finished; its result is in PackPage.result. */
int Ov006_UpdatePackPage(PackPage *page) {
    int signals = Script_GetSharedValue(0);

    switch (page->step) {
    case STEP_START:
        if (page->stepFrame == 3) {
            Ov006_OpenPackPage(page);
            page->step = STEP_LIST;
            page->stepFrame = 0;
        }
        break;
    case STEP_LIST:
        if (page->stepFrame == 3) {
            PackRow *row = &page->rows[CHOSEN_PACK(page)];

            Ov006_ShowPackInfo(&gOv006_PackInfo, 1);
            Ov006_SetInfoPerMille(&gOv006_PackInfo, row->perMille);
            Ov006_SetInfoOwned(&gOv006_PackInfo, row->owned);
            Ov006_SetInfoAllCards(&gOv006_PackInfo, row->id == 0 ? 1 : 0);
            Ov006_SetInfoPack(&gOv006_PackInfo, row->id, 0);
            Ov006_ShowPackBackground(page, 1);
            Ov006_ShowPackText(page, 1);
        } else if (page->stepFrame == 15) {
            page->ready = 1;
        }
        if (Ov006_UpdatePackInput(page) != 0) {
            PACK_PAGE_MEMORY->place.place = PACK_PAGE_MEMORY->page.place;
            signals |= SIGNAL_CLOSE;
            PACK_PAGE_MEMORY->place.places[0].row = PACK_PAGE_MEMORY->page.places[0].row;
            PACK_PAGE_MEMORY->place.places[0].first = PACK_PAGE_MEMORY->page.places[0].first;
            PACK_PAGE_MEMORY->place.places[0].count = PACK_PAGE_MEMORY->page.places[0].count;
            PACK_PAGE_MEMORY->place.places[0].flags = PACK_PAGE_MEMORY->page.places[0].flags;
            page->step = STEP_CLOSE;
            page->stepFrame = 0;
        }
        break;
    case STEP_CLOSE:
        if (page->stepFrame == 12) {
            Ov006_ShowPackText(page, 0);
        }
        if (Script_IsOpen(page->frame) == 0) {
            page->frame = 0;
            page->step = STEP_DONE;
            page->stepFrame = 0;
        }
        break;
    case STEP_DONE:
        return 1;
    }
    if (page->rows[CHOSEN_PACK(page)].id == 0) {
        signals |= SIGNAL_ALL_CARDS;
    } else {
        signals &= ~SIGNAL_ALL_CARDS;
    }
    Script_SetSharedValue(0, signals);
    page->stepFrame++;
    return 0;
}
