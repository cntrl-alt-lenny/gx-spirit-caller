#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

typedef struct Container {
    char          full[0x08];
    char          empty[0x08];
    int          *base;
    int           capacity;
    int           index;
    int           count;
} Container;

int OS_JamMessage(Container *c, int value, int flagarg)
{
    int irq = OS_DisableIrq();
    if (c->capacity <= c->count) {
        flagarg &= 1;
        do {
            if (flagarg == 0) {
                OS_RestoreIrq(irq);
                return 0;
            }
            OS_SleepThread(c);
        } while (c->capacity <= c->count);
    }
    c->index = (c->index + c->capacity - 1) % c->capacity;
    c->base[c->index] = value;
    c->count = c->count + 1;
    OS_WakeupThread(c->empty);
    OS_RestoreIrq(irq);
    return 1;
}
