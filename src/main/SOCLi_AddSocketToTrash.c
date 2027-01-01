#include "game/socket_lists.h"
#include "game/socket_service.h"

struct Socket;

void SOCLi_AddSocketToTrash(struct Socket *socket) {
    SOCLi_AddSocketToList(&gSoclTrashSockets, socket);
}
