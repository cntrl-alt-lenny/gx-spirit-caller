#include "ov004_wifi.h"

int Ov004_EndWhParentKeySharing(void) {
    int result;

    result = WM_EndKeySharing(&gOv004_WhWork->keys);
    if (result == 2) {
        return 1;
    }
    Ov004_SetWhError(result);
    return 0;
}
