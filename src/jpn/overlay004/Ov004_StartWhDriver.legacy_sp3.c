#include "ov004_wifi.h"

int Ov004_StartWhDriver(void) {
    int result;

    Ov004_SetWhState(3);
    result = WM_Initialize(gOv004_WhWork->driverWork, (WmCallback)Ov004_HandleWhInitialized, 2);
    if (result == 2) {
        return 1;
    }
    Ov004_SetWhError(result);
    Ov004_SetWhState(0xa);
    return 0;
}
