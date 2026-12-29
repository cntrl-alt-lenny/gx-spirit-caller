#include "../game/scene2d.h"
#include "../game/touch.h"

u32 Touch_IsHeld(void) {
    return gTouchState.held;
}
