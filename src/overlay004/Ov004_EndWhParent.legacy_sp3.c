#include "ov004_wifi.h"

int Ov004_EndWhParent(void) {
    int result = WM_EndParent(Ov004_HandleWhParentEnded);
    if (result == RADIO_ACCEPTED) {
        return 1;
    }
    Ov004_SetWhError(result);
    return 0;
}
