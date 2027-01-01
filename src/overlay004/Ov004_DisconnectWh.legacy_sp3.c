#include "ov004_wifi.h"

int Ov004_DisconnectWh(void) {
    int result;

    Ov004_SetWhState(RADIO_WAITING);
    result = WM_Disconnect(Ov004_HandleWhDisconnected, 0);
    if (result == RADIO_ACCEPTED) {
        return 1;
    }
    Ov004_SetWhError(result);
    Ov004_ResetWh();
    return 0;
}
