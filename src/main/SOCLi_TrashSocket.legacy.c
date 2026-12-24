#include <nitro/os_irq.h>

extern void SOCLi_CleanupSocket(int);
extern int data_0219ed4c;

void SOCLi_TrashSocket(void) {
    int state = OS_DisableIrq();
    while (data_0219ed4c != 0) {
        SOCLi_CleanupSocket(data_0219ed4c);
    }
    OS_RestoreIrq(state);
}
