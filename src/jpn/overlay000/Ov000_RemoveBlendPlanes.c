#include "../game/ov000_story.h"

void Ov000_RemoveBlendPlanes(int screen, int first, int second) {
    u8 restFirst;
    int restSecond;

    restFirst = ~first & gOv000_Screens.states[screen].blendFirst;
    restSecond = gOv000_Screens.states[screen].blendSecond;
    second = ~second & restSecond;
    restSecond = (u8)second;
    gOv000_Screens.states[screen].blendFirst = restFirst;
    gOv000_Screens.states[screen].blendSecond = restSecond;
    gOv000_Screens.states[screen].blendChanged = 1;
}
