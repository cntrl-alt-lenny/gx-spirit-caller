#include "../game/ov000_story.h"

void Ov000_AddBrightPlanes(int screen, int planes) {
    int all = planes | gOv000_Screens.states[screen].brightPlanes;

    if (all == PLANES_AND_BACKDROP) {
        gOv000_Screens.states[screen].wholeScreen = 1;
    }
    gOv000_Screens.states[screen].brightPlanes = all;
    gOv000_Screens.states[screen].brightChanged = 1;
}
