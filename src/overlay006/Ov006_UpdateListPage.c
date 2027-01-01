#include "game/ov006_core.h"

enum { STEP_START, STEP_LIST, STEP_DONE };

/* Returns 1 when the page is finished; its result is in ListPage.result. */
int Ov006_UpdateListPage(ListPage *page) {
    int signals = Script_GetSharedValue(SHARED_FLAGS);
    int step = page->step;

    switch (step) {
    case STEP_START:
        if (page->frame == 3) {
            Ov006_OpenListPage(page);
            page->step = STEP_LIST;
            page->frame = 0;
        }
        break;
    case STEP_LIST:
        if (page->frame == 15) {
            page->ready = 1;
        }
        if (Ov006_UpdateListInput(page) != 0) {
            page->step = STEP_DONE;
            page->frame = 0;
            signals |= SIGNAL_CLOSE;
        }
        break;
    case STEP_DONE:
        return 1;
    }

    if (gOv006_Drag.active != 0) {
        signals |= SIGNAL_DRAG;
    } else {
        signals &= ~SIGNAL_DRAG;
    }
    Script_SetSharedValue(SHARED_FLAGS, signals);

    if (page->timed != 0 && page->ready != 0) {
        page->extraFrames += gSharedState.extraFrames;
    }
    page->frame += 1;
    return 0;
}
