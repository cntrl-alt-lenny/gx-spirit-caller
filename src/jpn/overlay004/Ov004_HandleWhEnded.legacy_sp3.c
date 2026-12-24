#include "ov004_wifi.h"

void Ov004_HandleWhEnded(WirelessReply *result) {
    if (result->error != 0) {
        Ov004_SetWhState(0xa);
    } else {
        Ov004_SetWhState(0);
    }
}
