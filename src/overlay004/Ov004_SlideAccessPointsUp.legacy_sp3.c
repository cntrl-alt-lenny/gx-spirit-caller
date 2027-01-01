#include "ov004_wifi.h"

#define SLIDE_STEP 4                /* pixels in a frame */

void Ov004_SlideAccessPointsUp(UiTask *task, void *arg) {
    int rem;

    Ov004_LockScrollBar();
    Ov004_HideCursor();
    if (gOv004_AccessPointScroll > SLIDE_STEP) {
        gOv004_AccessPointScroll -= SLIDE_STEP;
    } else {
        gOv004_AccessPointScroll = 0;
    }
    rem = FX_ModS32(gOv004_AccessPointScroll, NETWORK_ROW_HEIGHT);
    if (rem == NETWORK_ROW_HEIGHT - SLIDE_STEP) {
        Ov004_DrawAccessPoints();
        return;
    }
    if (rem > NETWORK_ROW_HEIGHT - SLIDE_STEP) {
        gOv004_AccessPointScroll += NETWORK_ROW_HEIGHT - rem;
        rem = 0;
    }
    Ov004_PlaceAccessPointIcons();
    if (rem != 0) {
        return;
    }
    Ov004_SetScrollPosition(FX_DivS32(gOv004_AccessPointScroll * gOv004_AccessPoints->count,
                                      gOv004_AccessPoints->maxScroll));
    Ov004_UnlockScrollBar();
    Ov004_ShowAccessPointCursor();
    gOv004_AccessPoints->scrollTask = 0;
    Ov004_RemoveTask(UI_TASKS_FRAME, task);
}
