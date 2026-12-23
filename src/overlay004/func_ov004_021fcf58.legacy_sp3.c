#include "ov004_wifi.h"

void func_ov004_021fcf58(void)
{
    func_020945f4(data_ov004_02293c6c->received, 0, 0x100);
    func_020945f4(data_ov004_02293c6c->sendBuffer, 0, 0x100);
    data_ov004_02293c6c->sendPacket = (Packet *)data_ov004_02293c6c->sendBuffer;
}
