#include "ov004_wifi.h"

int Ov004_StartWhKeySharing(void) {
    int result;

    Ov004_SetWhState(RADIO_KEYS);
    result = WM_StartKeySharing(&gOv004_WhWork->keys, 0xd);
    if (result == RADIO_ACCEPTED) {
        return 1;
    }
    Ov004_SetWhError(result);
    return 0;
}
