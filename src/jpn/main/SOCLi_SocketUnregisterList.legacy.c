#include "../game/socket_service.h"
#include "../game/sockets.h"

Socket **SOCLi_SocketUnregisterList(Socket **head, Socket *p) {
    Socket **r = SOCLi_SocketGetNextPtr(head, p);

    if (r != 0) {
        *r = p->next;
    }
    return r;
}
