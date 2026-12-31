#include "../game/sockets.h"
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

/* The last command of a socket: closes the connection, ends the thread that runs this, and moves
 * the socket to the list whose memory SOCLi_TrashSocket frees. */
int SOCLi_CloseCallBack(CommandPacket *packet) {
    Socket *socket = packet->socket;
    int irq;

    if (Socket_IsStream(socket)) {
        OS_JoinThread(&socket->sendPipe->pipe.thread);
        CPS_TcpShutdown();
        CPS_TcpClose();
        CPS_SocRelease();
    }
    CPS_SocUnRegister();
    socket->flags &= ~(SOCKET_FLAG_BOUND | SOCKET_FLAG_CONNECTED);
    SOCLi_SendCommandPacket(socket->type == SOCKET_DATAGRAM_SENDER ? (void *)socket->sendPipe
                                                                   : (void *)socket->recvPipe,
                            0);
    irq = OS_DisableIrq();
    SOCLi_UnregisterOpenSocket((int)socket);
    SOCLi_AddSocketToTrash(socket);
    OS_RestoreIrq(irq);
    socket->flags |= SOCKET_FLAG_CLOSED;
    return 0;
}
