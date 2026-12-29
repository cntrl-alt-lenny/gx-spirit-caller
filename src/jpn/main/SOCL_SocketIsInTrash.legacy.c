#include "../game/socket_lists.h"
#include "../game/socket_service.h"

struct Socket;

int SOCL_SocketIsInTrash(int socket) {
    return SOCLi_SocketGetNextPtr(&gSoclTrashSockets, (struct Socket *)socket) != 0;
}
