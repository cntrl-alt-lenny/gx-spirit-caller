#include "ov004_wifi.h"

void Ov004_HandleAccessPointScrollBar(void) {
    int remainder;

    if (gOv004_AccessPoints->scrollTask != 0) {
        return;
    }
    if (gOv004_AccessPoints->delay != 0) {
        gOv004_AccessPoints->delay--;
    }

    switch (Ov004_GetScrollEvent()) {
    case SCROLL_EVENT_GRABBED:
        gOv004_AccessPoints->disabled = 1;
        Ov004_LockButtonBar();
        break;
    case SCROLL_EVENT_DRAGGED:
        if (gOv004_AccessPoints->delay == 0) {
            Ov004_HideCursor();
            gOv004_AccessPointScroll =
                FX_DivS32(Ov004_GetScrollPosition() * gOv004_AccessPoints->maxScroll,
                          gOv004_AccessPoints->count);
            Ov004_DrawAccessPoints();
            gOv004_AccessPoints->delay = 4;
        }
        break;
    case SCROLL_EVENT_MOVED:
        gOv004_AccessPoints->disabled = 0;
        Ov004_UnlockButtonBar();
        gOv004_AccessPointScroll =
            FX_DivS32(Ov004_GetScrollPosition() * gOv004_AccessPoints->maxScroll,
                      gOv004_AccessPoints->count);
        Ov004_PlaySound(UI_SOUND_SCROLL);
        Ov004_DrawAccessPoints();
        remainder = FX_ModS32(gOv004_AccessPointScroll, NETWORK_ROW_HEIGHT);
        if (remainder == 0) {
            Ov004_ShowAccessPointCursor();
        } else if (remainder < NETWORK_ROW_HEIGHT / 2) {
            gOv004_AccessPoints->scrollTask =
                Ov004_AddTask(UI_TASKS_FRAME, Ov004_SlideAccessPointsUp, 0, UI_TASK_PRIORITY);
        } else {
            gOv004_AccessPoints->scrollTask =
                Ov004_AddTask(UI_TASKS_FRAME, Ov004_SlideAccessPointsDown, 0, UI_TASK_PRIORITY);
        }
        break;
    case SCROLL_EVENT_UP:
        if (gOv004_AccessPointScroll == 0) {
            if (gOv004_AccessPoints->scrollRefused == 0) {
                Ov004_PlaySound(UI_SOUND_REFUSED);
                gOv004_AccessPoints->scrollRefused = 1;
            }
        } else {
            Ov004_PlaySound(UI_SOUND_SCROLL);
            gOv004_AccessPoints->scrollTask =
                Ov004_AddTask(UI_TASKS_FRAME, Ov004_SlideAccessPointsUp, 0, UI_TASK_PRIORITY);
        }
        break;
    case SCROLL_EVENT_DOWN:
        if (gOv004_AccessPoints->visibleCount <= 4U ||
            gOv004_AccessPointScroll == gOv004_AccessPoints->maxScroll) {
            if (gOv004_AccessPoints->scrollRefused == 0) {
                Ov004_PlaySound(UI_SOUND_REFUSED);
                gOv004_AccessPoints->scrollRefused = 1;
            }
        } else {
            Ov004_PlaySound(UI_SOUND_SCROLL);
            gOv004_AccessPoints->scrollTask =
                Ov004_AddTask(UI_TASKS_FRAME, Ov004_SlideAccessPointsDown, 0, UI_TASK_PRIORITY);
        }
        break;
    case SCROLL_EVENT_UP_RELEASED:
    case SCROLL_EVENT_DOWN_RELEASED:
        gOv004_AccessPoints->scrollRefused = 0;
        break;
    }
}
