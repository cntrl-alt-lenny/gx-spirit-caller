#include "../game/gs_sockets.h"
#include "../game/server_browser.h"
#include "../game/socket_service.h"

struct Socket;

/* Returns the number of bytes received, or -1 for an error. */
int Gs_ReceiveBuffer(int sock, void *buffer, int size, int flags) {
    return Gs_CheckSocketResult(SOC_ReceiveBuffer((struct Socket *)sock, (int)buffer, size, flags),
                                -1);
}
