#include "ov004_wifi.h"

extern u16 gOv004_AccessPointScroll;

void Ov004_HandleAccessPointScrollBar(void) {
    int remainder;

    if (gOv004_AccessPoints->scrollTask != 0) {
        return;
    }
    if (gOv004_AccessPoints->delay != 0) {
        gOv004_AccessPoints->delay--;
    }

    switch (Ov004_GetScrollEvent()) {
    case 1:
        gOv004_AccessPoints->disabled = 1;
        Ov004_LockButtonBar();
        break;
    case 2:
        if (gOv004_AccessPoints->delay == 0) {
            Ov004_HideCursor();
            gOv004_AccessPointScroll =
                FX_DivS32(Ov004_GetScrollPosition() * gOv004_AccessPoints->maxScroll,
                          gOv004_AccessPoints->count);
            Ov004_DrawAccessPoints();
            gOv004_AccessPoints->delay = 4;
        }
        break;
    case 3:
        gOv004_AccessPoints->disabled = 0;
        Ov004_UnlockButtonBar();
        gOv004_AccessPointScroll =
            FX_DivS32(Ov004_GetScrollPosition() * gOv004_AccessPoints->maxScroll,
                      gOv004_AccessPoints->count);
        Ov004_PlaySound(UI_SOUND_SCROLL);
        Ov004_DrawAccessPoints();
        remainder = FX_ModS32(gOv004_AccessPointScroll, 0x1c);
        if (remainder == 0) {
            Ov004_ShowAccessPointCursor();
        } else if (remainder < 0xe) {
            gOv004_AccessPoints->scrollTask =
                Ov004_AddTask(UI_TASKS_FRAME, Ov004_SlideAccessPointsUp, 0, UI_TASK_PRIORITY);
        } else {
            gOv004_AccessPoints->scrollTask =
                Ov004_AddTask(UI_TASKS_FRAME, Ov004_SlideAccessPointsDown, 0, UI_TASK_PRIORITY);
        }
        break;
    case 4:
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
    case 6:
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
    case 5:
    case 7:
        gOv004_AccessPoints->scrollRefused = 0;
        break;
    }
}
