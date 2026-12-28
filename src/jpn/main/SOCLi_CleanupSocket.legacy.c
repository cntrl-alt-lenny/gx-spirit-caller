#include <game/sockets.h>
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

extern void SOCLi_FreeCommandPipe(CommandPipe *pipe);
extern int SOCLi_SocketUnregisterTrash(int arg);

void SOCLi_CleanupSocket(Socket *p) {
    int flag;
    signed char mode;
    ReceivedDatagram *node;
    ReceivedDatagram *next;
    int saved;

    if (p == 0) {
        return;
    }
    p->flags = 0;
    mode = p->type;
    flag = 1;
    if (mode != 0) {
        if (mode != 4) {
            flag = 0;
        }
    }
    if (flag != 0) {
        SOCLi_FreeCommandPipe(&p->sendPipe->pipe);
        SOCLi_FreeCommandPipe(&p->recvPipe->pipe);
    } else if (mode == SOCKET_DATAGRAM) {
        node = p->recvPipe->firstDatagram;
        while (node != 0) {
            next = node->next;
            gSoclConfig->free(node);
            node = next;
        }
        p->recvPipe->datagramBytes = 0;
        p->recvPipe->lastDatagram = 0;
        p->recvPipe->firstDatagram = 0;
        OS_WakeupThread(&p->recvPipe->readers);
        SOCLi_FreeCommandPipe(&p->recvPipe->pipe);
    } else if (mode == SOCKET_DATAGRAM_SENDER) {
        SOCLi_FreeCommandPipe(&p->sendPipe->pipe);
    }
    saved = OS_DisableIrq();
    SOCLi_UnregisterOpenSocket((int)p);
    SOCLi_SocketUnregisterTrash((int)p);
    gSoclConfig->free(p);
    OS_RestoreIrq(saved);
}
