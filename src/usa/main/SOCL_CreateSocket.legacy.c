#include "../game/sockets.h"

/* Returns the socket as a number, or SOCL_ERROR_NO_MEMORY. */
int SOCL_CreateSocket(SocketSettings *settings) {
    Socket *socket = SOCLi_StartupSocket(settings);
    if (socket == 0) {
        return SOCL_ERROR_NO_MEMORY;
    }
    CommandPacket *packet = SOCLi_CreateCommandPacket(SOCLi_CreateSocketCallBack, socket, 1);
    SOCLi_ExecCommandPacketInCtrlPipe(socket, packet);
    return (int)socket;
}
