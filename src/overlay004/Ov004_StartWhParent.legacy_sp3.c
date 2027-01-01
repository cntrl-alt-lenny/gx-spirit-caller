#include "ov004_wifi.h"

int Ov004_StartWhParent(void) {
    int result;

    if ((u32)(gOv004_WhWork->phase - RADIO_LINKED) <= RADIO_KEYS - RADIO_LINKED) {
        return 1;
    }
    result = WM_StartParent(Ov004_HandleWhParentEvent);
    if (result != RADIO_ACCEPTED) {
        Ov004_SetWhError(result);
        return 0;
    }
    gOv004_WhWork->unk50 = 0;
    gOv004_WhWork->onlineMask = 1;
    return 1;
}
