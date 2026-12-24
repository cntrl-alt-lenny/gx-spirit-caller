#include <nitro/os_irq.h>

extern void OSi_InsertThreadToList(void *a0);
extern void OSi_RescheduleThread(void);
extern char gOsThreadInfo[];
extern char data_021a63e0[];

int OS_SetThreadPriority(char *a0, void *a1) {
    char *cur = *(char **)(gOsThreadInfo + 0x8);
    char *prev = 0;
    int state = OS_DisableIrq();

    while (cur != 0 && cur != a0) {
        prev = cur;
        cur = *(char **)(cur + 0x68);
    }

    if (cur == 0 || cur == data_021a63e0) {
        OS_RestoreIrq(state);
        return 0;
    }

    if (*(void **)(cur + 0x70) != a1) {
        if (prev == 0) {
            *(char **)(gOsThreadInfo + 0x8) = *(char **)(a0 + 0x68);
        } else {
            *(char **)(prev + 0x68) = *(char **)(a0 + 0x68);
        }
        *(void **)(a0 + 0x70) = a1;
        OSi_InsertThreadToList(a0);
        OSi_RescheduleThread();
    }

    OS_RestoreIrq(state);
    return 1;
}
