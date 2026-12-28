#include "../game/touch.h"

/* Compare the new press with the previous release, in pixels. */
int Touch_IsDoubleTapped(void) {
    if (gTouchState.pressed) {
        if ((int)Bits_Count(gTouchState.history & RECENT_PRESSES) >= 2) {
            int dy = gTouchState.releaseY - gTouchState.startY;
            int dx = gTouchState.releaseX - gTouchState.startX;

            if (dx * dx + dy * dy < 10 * 10) {
                return 1;
            }
        }
    }
    return 0;
}
