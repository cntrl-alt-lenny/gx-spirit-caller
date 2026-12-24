#include "ov004_wifi.h"

void Ov004_HandleWhWepKeySet(WirelessReply *result) {
    if (result->error != 0) {
        Ov004_SetWhError(result->error);
        Ov004_SetWhState(9);
        return;
    }
    if (Ov004_StartWhParent() == 0) {
        Ov004_SetWhState(9);
    }
}
