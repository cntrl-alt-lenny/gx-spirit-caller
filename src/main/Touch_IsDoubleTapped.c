#include "game/touch.h"

/* Compare the new press with the previous release, in pixels. */
int Touch_IsDoubleTapped(void) {
    if (data_02103d74.pressed) {
        if ((int)Bits_Count(data_02103d74.history & RECENT_PRESSES) >= 2) {
            int dy = data_02103d74.releaseY - data_02103d74.startY;
            int dx = data_02103d74.releaseX - data_02103d74.startX;

            if (dx * dx + dy * dy < 10 * 10) {
                return 1;
            }
        }
    }
    return 0;
}
