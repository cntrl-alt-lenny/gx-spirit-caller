#include "../game/ov000_story.h"

void Ov000_SetBlendWeights(int screen, int first, int second) {
    gOv000_Screens.states[screen].firstWeight = (u8)first;
    gOv000_Screens.states[screen].secondWeight = (u8)second;
    gOv000_Screens.states[screen].weightsChanged = 1;
}
