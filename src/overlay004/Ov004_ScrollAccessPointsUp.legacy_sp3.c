#include "ov004_wifi.h"

extern u16 gOv004_AccessPointScroll;

void Ov004_ScrollAccessPointsUp(void) {
    if (gOv004_AccessPointScroll == 0) {
        if (gOv004_AccessPoints->refused != 0) {
            return;
        }
        Ov004_PlaySound(UI_SOUND_REFUSED);
        gOv004_AccessPoints->refused = 1;
    } else {
        Ov004_PlaySound(UI_SOUND_SCROLL);
        gOv004_AccessPoints->scrollTask = Ov004_AddTask(UI_TASKS_FRAME, Ov004_SlideAccessPointsUp,
                                                        0, UI_TASK_PRIORITY);
    }
}
