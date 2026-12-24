#include "../game/ov000_story.h"

void Ov000_SetBrightness(int screen, int brightness) {
    gOv000_Screens.states[screen].brightness = (u8)brightness;
}
