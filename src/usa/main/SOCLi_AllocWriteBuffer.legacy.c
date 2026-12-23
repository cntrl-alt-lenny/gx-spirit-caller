#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

extern int SOCLi_GetWriteBufferFreeSize(void *a0);

int SOCLi_AllocWriteBuffer(void *a0, int a1, int a2, int *a3, int a4) {
    int limit = a2;
    char *base;
    int result;
    int irq;
    int keepGoing;

    base = *(char **)((char *)a0 + 0x68);
    if (limit > a1) {
        limit = a1;
    }
    irq = OS_DisableIrq();
    keepGoing = a4 & 1;

    for (;;) {
        result = SOCLi_GetWriteBufferFreeSize(a0);
        if (result >= limit) {
            *a3 = *(unsigned short *)(base + 0x100);
            if (result >= a1) {
                result = a1;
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
