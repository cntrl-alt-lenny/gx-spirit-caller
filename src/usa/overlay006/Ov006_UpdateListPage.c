#include "../game/ov006_core.h"

/* Returns 1 when the page is finished; its result is in ListPage.result. */
int Ov006_UpdateListPage(ListPage *page) {
    int flags = Script_GetSharedValue(0);
    int step = page->step;

    switch (step) {
    case 0:
        if (page->frame == 3) {
            Ov006_OpenListPage(page);
            page->step = 1;
            page->frame = 0;
        }
        break;
    case 1:
        if (page->frame == 15) {
            page->ready = 1;
        }
        if (Ov006_UpdateListInput(page) != 0) {
            page->step = 2;
            page->frame = 0;
            flags |= 1;
        }
        break;
    case 2:
        return 1;
    }

    if (gOv006_Drag.active != 0) {
        flags |= 2;
    } else {
        flags &= ~2;
    }
    Script_SetSharedValue(0, flags);

    if (page->timed != 0 && page->ready != 0) {
        page->extraFrames += gSharedState.extraFrames;
    }
    page->frame += 1;
    return 0;
}
