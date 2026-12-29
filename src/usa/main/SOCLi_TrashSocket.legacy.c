#include "../game/socket_lists.h"
#include "../game/socket_service.h"
#include <nitro/os_irq.h>

struct Socket;

void SOCLi_TrashSocket(void) {
    int state = OS_DisableIrq();
    while (gSoclTrashSockets != 0) {
        SOCLi_CleanupSocket(gSoclTrashSockets);
    }
    OS_RestoreIrq(state);
}
