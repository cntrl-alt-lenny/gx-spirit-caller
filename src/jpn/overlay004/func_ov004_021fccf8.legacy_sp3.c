#include "ov004_wifi.h"

void func_ov004_021fccf8(void)
{
    func_02094500(data_ov004_02293a0c->received, 0, 0x100);
    func_02094500(data_ov004_02293a0c->sendBuffer, 0, 0x100);
    data_ov004_02293a0c->sendPacket = (Packet *)data_ov004_02293a0c->sendBuffer;
}
