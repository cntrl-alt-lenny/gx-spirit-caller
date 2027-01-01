#include "ov004_wifi.h"

int Ov004_SetWhParentParam(void) {
    int result;

    Ov004_SetWhState(RADIO_WAITING);
    result = WM_SetParentParameter(Ov004_HandleWhParentParamSet, &gOv004_WhWork->host);
    if (result == RADIO_ACCEPTED) {
        return 1;
    }
    Ov004_SetWhError(result);
    Ov004_SetWhState(RADIO_FAILED);
    return 0;
}
