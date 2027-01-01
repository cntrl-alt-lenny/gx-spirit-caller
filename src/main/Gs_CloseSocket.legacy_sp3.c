/* Closes a socket; -1 on failure. */

#include "game/buddy_service.h"
#include "game/gs_sockets.h"

int Gs_CloseSocket(int socket) {
    return Gs_CheckSocketResult(SOC_CloseSocket(socket), -1);
}
