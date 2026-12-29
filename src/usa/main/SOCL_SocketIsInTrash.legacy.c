#include "../game/socket_service.h"

struct Socket;
extern struct Socket *gSoclTrashSockets;

int SOCL_SocketIsInTrash(int socket) {
    return SOCLi_SocketGetNextPtr(&gSoclTrashSockets, (struct Socket *)socket) != 0;
}
