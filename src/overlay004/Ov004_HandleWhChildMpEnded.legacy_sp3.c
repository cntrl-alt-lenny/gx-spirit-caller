#include "ov004_wifi.h"

void Ov004_HandleWhChildMpEnded(WmEvent *event) {
    if (event->head.error != 0) {
        Ov004_SetWhError(event->head.error);
        Ov004_FinalizeWh();
    } else if (Ov004_DisconnectWh() == 0) {
        Ov004_SetWhState(RADIO_FAILED);
    }
}
