#include "../game/socket_service.h"

struct Socket;
extern struct Socket *gSoclTrashSockets;

int SOCLi_SocketUnregisterTrash(int arg) {
    return (int)SOCLi_SocketUnregisterList(&gSoclTrashSockets, (struct Socket *)arg);
}
