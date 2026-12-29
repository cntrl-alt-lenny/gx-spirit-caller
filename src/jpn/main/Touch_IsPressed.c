#include "../game/scene2d.h"
#include "../game/touch.h"

u32 Touch_IsPressed(void) {
    return gTouchState.pressed;
}
