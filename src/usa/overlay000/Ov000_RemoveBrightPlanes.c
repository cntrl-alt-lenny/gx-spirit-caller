#include "../game/ov000_story.h"

void Ov000_RemoveBrightPlanes(int screen, int planes) {
    int rest = ~planes & gOv000_Screens.states[screen].brightPlanes;

    if (rest != PLANES_AND_BACKDROP) {
        gOv000_Screens.states[screen].wholeScreen = 0;
    }
    gOv000_Screens.states[screen].brightPlanes = rest;
    gOv000_Screens.states[screen].brightChanged = 1;
}
