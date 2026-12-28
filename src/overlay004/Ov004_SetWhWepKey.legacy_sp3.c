#include "ov004_wifi.h"

int Ov004_SetWhWepKey(void) {
    int result;
    int mode;
    RadioSession *s;

    Ov004_SetWhState(3);
    s = gOv004_WhWork;
    mode = s->prepareKey(s->networkKey, s);
    result = WM_SetWEPKey((WmCallback)Ov004_HandleWhWepKeySet, mode, gOv004_WhWork->networkKey);
    if (result == 2) {
        return 1;
    }
    Ov004_SetWhError(result);
    Ov004_SetWhState(9);
    return 0;
}
