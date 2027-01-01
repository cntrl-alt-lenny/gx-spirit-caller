#include "ov004_wifi.h"

int Ov004_EndWhParentMp(void) {
    int result;

    Ov004_SetWhState(RADIO_WAITING);
    result = WM_EndMP(Ov004_HandleWhParentMpEnded);
    if (result == RADIO_ACCEPTED) {
        return 1;
    }
    Ov004_SetWhError(result);
    return 0;
}
