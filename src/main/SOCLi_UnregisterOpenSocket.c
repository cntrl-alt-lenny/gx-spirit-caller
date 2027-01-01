#include "game/socket_lists.h"
#include "game/socket_service.h"

struct Socket;

int SOCLi_UnregisterOpenSocket(int arg) {
    return (int)SOCLi_SocketUnregisterList(&gSoclSocketList, (struct Socket *)arg);
}
