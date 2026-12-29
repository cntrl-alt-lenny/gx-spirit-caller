#include "../game/socket_lists.h"
#include "../game/socket_service.h"

struct Socket;

int SOCLi_SocketUnregisterTrash(int arg) {
    return (int)SOCLi_SocketUnregisterList(&gSoclTrashSockets, (struct Socket *)arg);
}
