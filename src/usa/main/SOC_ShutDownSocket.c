/* SOC_ShutDownSocket: minimal pass-through thunk to SOCL_Shutdown. */

#include "../game/gs_sockets.h"
#include "../game/socket_service.h"

struct Socket;

int SOC_ShutDownSocket(int socket) {
    return SOCL_Shutdown((struct Socket *)socket);
}
