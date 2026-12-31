#include "../game/sockets.h"

int SOCLi_ConsumeCallBack(CommandPacket *packet) {
    return SOCLi_ConsumeCPSBuffer(packet->socket);
}
