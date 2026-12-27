#include <nitro/os_irq.h>

extern void OSi_InsertThreadToList(void *node);
extern void OSi_RescheduleThread(void);
extern char gOsThreadInfo[];
extern char data_021a6300[];

int OS_SetThreadPriority(char *thread, void *priority) {
    char *cur = *(char **)(gOsThreadInfo + 0x8);
    char *prev = 0;
    int state = OS_DisableIrq();

    while (cur != 0 && cur != thread) {
        prev = cur;
        cur = *(char **)(cur + 0x68);
    }

    if (cur == 0 || cur == data_021a6300) {
        OS_RestoreIrq(state);
        return 0;
    }

    if (*(void **)(cur + 0x70) != priority) {
        if (prev == 0) {
            *(char **)(gOsThreadInfo + 0x8) = *(char **)(thread + 0x68);
        } else {
            *(char **)(prev + 0x68) = *(char **)(thread + 0x68);
        }
        *(void **)(thread + 0x70) = priority;
        OSi_InsertThreadToList(thread);
        OSi_RescheduleThread();
    }

    OS_RestoreIrq(state);
    return 1;
}
