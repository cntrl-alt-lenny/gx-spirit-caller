#include "../game/socket_config.h"
#include "../game/socket_service.h"
#include <nitro/os_irq.h>

/* gSoclStartupSocket was opened at startup and stays open here. */

#include "../game/sockets.h"

extern Socket *gSoclSocketList; /* list head   */
extern Socket *gSoclTrashSockets;

int SOCL_CloseAll(void) {
    Socket *socket;
    int saved;

    for (;;) {
        saved = OS_DisableIrq();
        socket = gSoclSocketList;
        if (socket != 0) {
            Socket *startupSocket = gSoclStartupSocket;

            do {
                if (socket != startupSocket && !(socket->flags & SOCKET_FLAG_CLOSING)) {
                    break;
                }
                socket = socket->next;
            } while (socket != 0);
        }
        OS_RestoreIrq(saved);
        if (socket == 0) {
            break;
        }
        SOCL_Close(socket);
    }
    if (gSoclSocketList == 0 ||
        (gSoclSocketList == gSoclStartupSocket && gSoclSocketList->next == 0)) {
        if (gSoclTrashSockets == 0) {
            return 0;
        }
    }
    return SOCL_ERROR_BUSY;
}
