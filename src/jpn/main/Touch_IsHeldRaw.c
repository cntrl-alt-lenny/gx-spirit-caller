#include "../game/scene2d.h"
#include "../game/touch.h"

int Touch_IsHeldRaw(void) {
    return gTouchState.rawHeld;
}
