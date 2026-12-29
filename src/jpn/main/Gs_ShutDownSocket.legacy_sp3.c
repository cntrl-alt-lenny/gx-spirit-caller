/* Shuts the socket down; returns -1 for an error. The second argument is not used. */
#include "../game/buddy_service.h"
#include "../game/gs_sockets.h"

int Gs_ShutDownSocket(int socket, int unused) {
    return Gs_CheckSocketResult(SOC_ShutDownSocket(socket), -1);
}
