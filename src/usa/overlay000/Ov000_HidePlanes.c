#include "../game/ov000_story.h"

void Ov000_HidePlanes(int screen, int planes) {
    u8 rest = ~planes & gOv000_Screens.states[screen].planes;

    gOv000_Screens.states[screen].planes = rest;
}
