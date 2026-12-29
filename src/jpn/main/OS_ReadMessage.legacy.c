/* The do/while form is needed to match. */
#include "../game/thread_ops.h"
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

#include <nitro/os_message.h>

int OS_ReadMessage(OSMessageQueue *c, void **out, int flagarg) {
    int irq = OS_DisableIrq();

    if (c->used == 0) {
        int flag = flagarg & 1;
        void *sub = &c->recvQueue;

        do {
            if (flag == 0) {
                OS_RestoreIrq(irq);
                return 0;
            }
            OS_SleepThread(sub);
        } while (c->used == 0);
    }
    if (out != 0) {
        *out = c->slots[c->first];
    }
    OS_RestoreIrq(irq);
    return 1;
}
