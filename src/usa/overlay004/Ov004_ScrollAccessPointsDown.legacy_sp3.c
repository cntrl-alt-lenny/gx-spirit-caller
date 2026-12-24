#include "ov004_wifi.h"

extern u16 gOv004_AccessPointScroll;

void Ov004_ScrollAccessPointsDown(void) {
    if (gOv004_AccessPointScroll == gOv004_AccessPoints->maxScroll ||
        gOv004_AccessPoints->visibleCount <= 4) {
        if (gOv004_AccessPoints->refused != 0) {
            return;
        }
        Ov004_PlaySound(UI_SOUND_REFUSED);
        gOv004_AccessPoints->refused = 1;
    } else {
        Ov004_PlaySound(UI_SOUND_SCROLL);
        gOv004_AccessPoints->scrollTask = Ov004_AddTask(UI_TASKS_FRAME, Ov004_SlideAccessPointsDown,
                                                        0, UI_TASK_PRIORITY);
    }
}
