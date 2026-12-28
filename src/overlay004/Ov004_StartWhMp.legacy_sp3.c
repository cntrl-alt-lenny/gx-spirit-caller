#include "ov004_wifi.h"

int Ov004_StartWhMp(void) {
    int result;

    if ((u32)(gOv004_WhWork->phase - 4) <= 2) {
        return 1;
    }
    Ov004_SetWhState(4);
    result = WM_StartMP((WmCallback)Ov004_HandleWhMpEvent, gOv004_WhWork->incoming,
                        (u16)gOv004_WhWork->incomingBytes, gOv004_WhWork->outgoing,
                        gOv004_WhWork->outgoingBytes, 1);
    if (result == 2) {
        return 1;
    }
    Ov004_SetWhError(result);
    return 0;
}
