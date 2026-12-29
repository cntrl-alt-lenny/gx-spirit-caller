/* SOC_CloseSocket: minimal pass-through thunk to SOCL_Close. */

#include "../game/gs_sockets.h"
#include "../game/socket_service.h"

struct Socket;

int SOC_CloseSocket(int socket) {
    return SOCL_Close((struct Socket *)socket);
}
