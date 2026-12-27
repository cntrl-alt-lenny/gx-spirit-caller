#include <nitro/os_irq.h>

extern void OSi_EnqueueTail(void *queue, void *item);
extern void OS_SleepThread(void *x);
extern char gOsThreadInfo[];

void OS_LockMutex(char *mutex) {
    int state;
    void *owner;

    state = OS_DisableIrq();
    owner = *(void **)(gOsThreadInfo + 4);
    for (;;) {
        if (*(void **)(mutex + 8) == 0) {
            *(void **)(mutex + 8) = owner;
            *(int *)(mutex + 0xc) = *(int *)(mutex + 0xc) + 1;
            OSi_EnqueueTail(owner, mutex);
            break;
        }
        if (*(void **)(mutex + 8) == owner) {
            *(int *)(mutex + 0xc) = *(int *)(mutex + 0xc) + 1;
            break;
        }
        *(void **)((char *)owner + 0x84) = mutex;
        OS_SleepThread(mutex);
        *(void **)((char *)owner + 0x84) = 0;
    }
    OS_RestoreIrq(state);
}
