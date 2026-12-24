#include "ov004_wifi.h"

extern u16 gOv004_AccessPointScroll;

void Ov004_SlideAccessPointsUp(UiTask *task, void *arg) {
    int rem;

    Ov004_LockScrollBar();
    Ov004_HideCursor();
    if (gOv004_AccessPointScroll > 4) {
        gOv004_AccessPointScroll -= 4;
    } else {
        gOv004_AccessPointScroll = 0;
    }
    rem = FX_ModS32(gOv004_AccessPointScroll, 0x1c);
    if (rem == 0x18) {
        Ov004_DrawAccessPoints();
        return;
    }
    if (rem > 0x18) {
        gOv004_AccessPointScroll += 0x1c - rem;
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
