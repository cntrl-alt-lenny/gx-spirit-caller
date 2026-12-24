#include "ov004_wifi.h"

void Ov004_HandleWhChildMpEnded(WirelessReply *result) {
    if (result->error != 0) {
        Ov004_SetWhError(result->error);
        Ov004_FinalizeWh();
    } else if (Ov004_DisconnectWh() == 0) {
        Ov004_SetWhState(9);
    }
}
