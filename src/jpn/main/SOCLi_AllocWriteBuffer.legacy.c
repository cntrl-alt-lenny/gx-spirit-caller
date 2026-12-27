#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

extern int SOCLi_GetWriteBufferFreeSize(void *socket);

int SOCLi_AllocWriteBuffer(void *socket, int requested, int maximum, int *offset, int flags) {
    int limit = maximum;
    char *base;
    int result;
    int irq;
    int keepGoing;

    base = *(char **)((char *)socket + 0x68);
    if (limit > requested) {
        limit = requested;
    }
    irq = OS_DisableIrq();
    keepGoing = flags & 1;
    for (;;) {
        result = SOCLi_GetWriteBufferFreeSize(socket);
        if (result >= limit) {
            *offset = *(unsigned short *)(base + 0x100);
            if (result >= requested) {
                result = requested;
            }
            break;
        }
        if (!keepGoing) {
            result = 0;
            break;
        }
        OS_SleepThread(base + 0x104);
    }
    OS_RestoreIrq(irq);
    return result;
}
