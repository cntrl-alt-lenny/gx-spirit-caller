#include "../game/ov004_setup_state.h"
#include "ov004_wifi.h"
#include <nitro/pm.h>

static inline int IsLidClosed(void) {
    return (SHARED_KEYS & SHARED_KEYS_LID) >> 15;
}

/* Switches the screens off while the console is closed. */
void Ov004_UpdateScreenPower(void) {
    if (gOv004_ScreensOff) {
        if (IsLidClosed()) {
            return;
        }
        if (PM_SetLCDPower(TRUE)) {
            gOv004_ScreensOff = FALSE;
        }
    } else {
        if (!IsLidClosed()) {
            return;
        }
        if (PM_SetLCDPower(FALSE)) {
            gOv004_ScreensOff = TRUE;
        }
    }
}
