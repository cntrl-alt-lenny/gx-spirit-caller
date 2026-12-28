#include "../game/sockets.h"

extern Socket **SOCLi_SocketGetNextPtr(Socket **head, Socket *target);

Socket **SOCLi_SocketUnregisterList(Socket **head, Socket *p) {
    Socket **r = SOCLi_SocketGetNextPtr(head, p);

    if (r != 0) {
        *r = p->next;
    }
    return r;
}
