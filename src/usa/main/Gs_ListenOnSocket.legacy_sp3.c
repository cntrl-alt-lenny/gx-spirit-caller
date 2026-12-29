/* The caller supplies a backlog, but the socket function only takes the socket. */
#include "../game/gs_sockets.h"

int Gs_ListenOnSocket(int sock, int backlog) {
    return Gs_CheckSocketResult(SOC_ListenOnSocket(sock), -1);
}
