#include "../game/scene2d.h"
#include "../game/touch.h"

u32 Touch_IsReleased(void) {
    return gTouchState.released;
}
