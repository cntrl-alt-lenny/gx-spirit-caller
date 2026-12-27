#include "../game/touch.h"

int Touch_IsPressedTwice(void) {
    if (data_02103c94.pressed) {
        if ((int)Bits_Count(data_02103c94.history & RECENT_PRESSES) >= 2) {
            return 1;
        }
    }
    return 0;
}
