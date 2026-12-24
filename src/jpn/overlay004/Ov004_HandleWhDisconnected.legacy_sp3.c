#include "ov004_wifi.h"

void Ov004_HandleWhDisconnected(WirelessReply *arg) {
    if (arg->error != 0) {
        Ov004_SetWhError(arg->error);
        return;
    }
    Ov004_SetWhState(1);
}
