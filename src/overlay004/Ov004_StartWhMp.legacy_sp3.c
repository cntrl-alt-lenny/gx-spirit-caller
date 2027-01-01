#include "ov004_wifi.h"

int Ov004_StartWhMp(void) {
    int result;

    /* Linked already, with or without an exchange. */
    if ((u32)(gOv004_WhWork->phase - RADIO_LINKED) <= RADIO_KEYS - RADIO_LINKED) {
        return 1;
    }
    Ov004_SetWhState(RADIO_LINKED);
    result = WM_StartMP(Ov004_HandleWhMpEvent, gOv004_WhWork->incoming,
                        (u16)gOv004_WhWork->incomingBytes, gOv004_WhWork->outgoing,
                        gOv004_WhWork->outgoingBytes, 1);
    if (result == RADIO_ACCEPTED) {
        return 1;
    }
    Ov004_SetWhError(result);
    return 0;
}
