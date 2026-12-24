#include "../game/ov000_story.h"

void Ov000_AddBlendPlanes(int screen, int first, int second) {
    u8 allFirst;
    int allSecond;

    first |= gOv000_Screens.states[screen].blendFirst;
    allFirst = first;
    allSecond = gOv000_Screens.states[screen].blendSecond;
    second |= allSecond;
    allSecond = (u8)second;
    gOv000_Screens.states[screen].blendFirst = allFirst;
    gOv000_Screens.states[screen].blendSecond = allSecond;
    gOv000_Screens.states[screen].blendChanged = 1;
}
