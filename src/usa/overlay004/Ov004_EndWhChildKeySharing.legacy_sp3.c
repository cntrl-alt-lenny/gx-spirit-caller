#include "ov004_wifi.h"

int Ov004_EndWhChildKeySharing(void) {
    int result;

    if (gOv004_WhWork->phase != 6) {
        return 0;
    }
    Ov004_SetWhState(3);
    result = WM_EndKeySharing(&gOv004_WhWork->keys);
    if (result == 2) {
        return 1;
    }
    Ov004_SetWhError(result);
    return 0;
}
