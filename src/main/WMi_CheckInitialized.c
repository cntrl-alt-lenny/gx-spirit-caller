#include "game/wireless_library.h"

int WMi_CheckInitialized(void) {
    if (gWmInitialized != 0) {
        return 0;
    }
    return WM_ERRCODE_ILLEGAL_STATE;
}
