#include "../game/ov000_story.h"

void Ov000_ShowPlanes(int screen, int planes) {
    u8 all = planes | gOv000_Screens.states[screen].planes;

    gOv000_Screens.states[screen].planes = all;
}
