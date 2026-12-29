/* SOC_ListenOnSocket: minimal pass-through thunk to SOCL_Listen. */

#include "../game/gs_sockets.h"
#include "../game/socket_service.h"

struct Socket;

int SOC_ListenOnSocket(int socket) {
    return SOCL_Listen((struct Socket *)socket);
}
