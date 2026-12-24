#include "../game/ov000_core.h"

void Ov000_SetButtonAnimation(Ov000Button *button, int animation, int frame) {
    u8 animation8 = animation, frame8 = frame;

    button->animation = animation8;
    button->frame = frame8;
}
