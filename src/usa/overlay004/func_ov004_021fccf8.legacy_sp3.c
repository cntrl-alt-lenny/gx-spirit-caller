#include "ov004_wifi.h"

void func_ov004_021fccf8(void)
{
    MI_CpuFill8(data_ov004_02293a0c->received, 0, 0x100);
    MI_CpuFill8(data_ov004_02293a0c->sendBuffer, 0, 0x100);
    data_ov004_02293a0c->sendPacket = (Packet *)data_ov004_02293a0c->sendBuffer;
}
