#include "ov004_wifi.h"

#define SLIDE_STEP 4                /* pixels in a frame */

void Ov004_SlideAccessPointsDown(UiTask *a, void *arg) {
    int rem;

    Ov004_LockScrollBar();
    Ov004_HideCursor();
    gOv004_AccessPointScroll += SLIDE_STEP;
    rem = FX_ModS32(gOv004_AccessPointScroll, NETWORK_ROW_HEIGHT);
    if (rem >= SLIDE_STEP) {
        Ov004_PlaceAccessPointIcons();
        return;
    }
    gOv004_AccessPointScroll -= rem;
    Ov004_DrawAccessPoints();
    Ov004_SetScrollPosition(FX_DivS32(gOv004_AccessPointScroll * gOv004_AccessPoints->count,
                                      gOv004_AccessPoints->maxScroll));
    Ov004_UnlockScrollBar();
    Ov004_ShowAccessPointCursor();
    gOv004_AccessPoints->scrollTask = 0;
    Ov004_RemoveTask(UI_TASKS_FRAME, a);
}
