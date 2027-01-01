#include "ov004_wifi.h"

int Ov004_StartWhReset(void) {
    int result;

    Ov004_SetWhState(RADIO_WAITING);
    result = WM_Reset(Ov004_HandleWhReset);
    if (result == RADIO_ACCEPTED) {
        return 1;
    }
    Ov004_SetWhError(result);
    return 0;
}
