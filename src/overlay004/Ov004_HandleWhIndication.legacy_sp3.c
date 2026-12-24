#include "ov004_wifi.h"

void Ov004_HandleWhIndication(WirelessReply *msg) {
    if (msg->error != 8) {
        return;
    }
    Ov004_SetWhState(9);
    func_02093bfc();
}
