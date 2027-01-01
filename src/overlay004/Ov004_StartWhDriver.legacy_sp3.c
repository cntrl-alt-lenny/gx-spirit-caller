#include "ov004_wifi.h"

int Ov004_StartWhDriver(void) {
    int result;

    Ov004_SetWhState(RADIO_WAITING);
    result = WM_Initialize(gOv004_WhWork->driverWork, Ov004_HandleWhInitialized, 2);
    if (result == RADIO_ACCEPTED) {
        return 1;
    }
    Ov004_SetWhError(result);
    Ov004_SetWhState(RADIO_FATAL);
    return 0;
}
