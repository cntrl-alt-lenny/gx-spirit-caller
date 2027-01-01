#include "ov004_wifi.h"

int Ov004_SetWhWepKey(void) {
    int result;
    int mode;
    RadioSession *s;

    Ov004_SetWhState(RADIO_WAITING);
    s = gOv004_WhWork;
    mode = s->prepareKey(s->networkKey, s);
    result = WM_SetWEPKey(Ov004_HandleWhWepKeySet, mode, gOv004_WhWork->networkKey);
    if (result == RADIO_ACCEPTED) {
        return 1;
    }
    Ov004_SetWhError(result);
    Ov004_SetWhState(RADIO_FAILED);
    return 0;
}
