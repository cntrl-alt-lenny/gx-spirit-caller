#include "../game/sockets.h"
#include <nitro/os_irq.h>

/* Removes the bytes already read from the receive buffer and returns how many. */
int SOCLi_ConsumeCPSBuffer(Socket *socket) {
    RecvPipe *recvPipe = socket->recvPipe;
    int saved = OS_DisableIrq();
    int size = recvPipe->consumed;

    if (size != 0) {
        recvPipe->consumed = 0;
        CPS_SocConsume(size);
    }
    OS_RestoreIrq(saved);
    return size;
}
