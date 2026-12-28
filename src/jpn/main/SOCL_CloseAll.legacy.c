#include <nitro/os_irq.h>

#include "../game/sockets.h"

extern int SOCL_Close(Socket *self);
extern Socket *gSoclStartupSocket; /* active head */
extern Socket *gSoclSocketList; /* list head   */
extern Socket *gSoclTrashSockets;

int SOCL_CloseAll(void) {
    Socket *cur;
    int saved;

    for (;;) {
        saved = OS_DisableIrq();
        cur = gSoclSocketList;
        if (cur != 0) {
            Socket *n = gSoclStartupSocket;

            do {
                if (cur != n && !(cur->flags & 0x10)) {
                    break;
                }
                cur = cur->next;
            } while (cur != 0);
        }
        OS_RestoreIrq(saved);
        if (cur == 0) {
            break;
        }
        SOCL_Close(cur);
    }
    if (gSoclSocketList != 0) {
        if (gSoclSocketList != gSoclStartupSocket) {
            goto ret_bad;
        }
        if (gSoclSocketList->next != 0) {
            goto ret_bad;
        }
    }
    if (gSoclTrashSockets == 0) {
        return 0;
    }
ret_bad:
    return ~0x19;
}
