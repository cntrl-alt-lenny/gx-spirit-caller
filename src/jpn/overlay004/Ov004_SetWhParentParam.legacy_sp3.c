#include "ov004_wifi.h"

int Ov004_SetWhParentParam(void) {
    int result;

    Ov004_SetWhState(3);
    result = WM_SetParentParameter(Ov004_HandleWhParentParamSet, &gOv004_WhWork->host);
    if (result == 2) {
        return 1;
    }
    Ov004_SetWhError(result);
    Ov004_SetWhState(9);
    return 0;
}
