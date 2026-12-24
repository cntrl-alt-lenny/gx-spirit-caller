#include "ov004_wifi.h"

void Ov004_ClearMoveBuffers(void) {
    MI_CpuFill8(gOv004_MoveWork->received, 0, 0x100);
    MI_CpuFill8(gOv004_MoveWork->sendBuffer, 0, 0x100);
    gOv004_MoveWork->sendPacket = (Packet *)gOv004_MoveWork->sendBuffer;
}
