#include "../game/touch.h"

int Touch_IsPressedTwice(void) {
    if (gTouchState.pressed) {
        if ((int)Bits_Count(gTouchState.history & RECENT_PRESSES) >= 2) {
            return 1;
        }
    }
    return 0;
}
