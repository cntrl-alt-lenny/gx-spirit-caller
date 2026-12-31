#include "../game/sockets.h"

int SOCLi_ShutdownCallBack(CommandPacket *packet) {
    if (Socket_IsStream(packet->socket)) {
        CPS_TcpShutdown();
    }
    return 0;
}
