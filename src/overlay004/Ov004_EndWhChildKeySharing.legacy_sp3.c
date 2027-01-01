#include "ov004_wifi.h"

int Ov004_EndWhChildKeySharing(void) {
    int result;

    if (gOv004_WhWork->phase != RADIO_KEYS) {
        return 0;
    }
    Ov004_SetWhState(RADIO_WAITING);
    result = WM_EndKeySharing(&gOv004_WhWork->keys);
    if (result == RADIO_ACCEPTED) {
        return 1;
    }
    Ov004_SetWhError(result);
    return 0;
}
