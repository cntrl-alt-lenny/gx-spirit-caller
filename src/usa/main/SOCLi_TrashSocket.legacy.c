#include "../game/socket_service.h"
#include <nitro/os_irq.h>

struct Socket;
extern struct Socket *gSoclTrashSockets;

void SOCLi_TrashSocket(void) {
    int state = OS_DisableIrq();
    while (gSoclTrashSockets != 0) {
        SOCLi_CleanupSocket(gSoclTrashSockets);
    }
    OS_RestoreIrq(state);
}
