#include "../game/thread_ops.h"
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

#include <nitro/os_message.h>

int OS_JamMessage(OSMessageQueue *c, void *value, int flagarg) {
    int irq = OS_DisableIrq();
    if (c->capacity <= c->used) {
        flagarg &= 1;
        do {
            if (flagarg == 0) {
                OS_RestoreIrq(irq);
                return 0;
            }
            OS_SleepThread(c);
        } while (c->capacity <= c->used);
    }
    c->first = (c->first + c->capacity - 1) % c->capacity;
    c->slots[c->first] = value;
    c->used = c->used + 1;
    OS_WakeupThread(&c->recvQueue);
    OS_RestoreIrq(irq);
    return 1;
}
