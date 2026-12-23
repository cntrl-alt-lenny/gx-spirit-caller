#include <nitro/os_irq.h>

extern void SOCLi_CleanupSocket(void);
extern int data_0219ec6c;

void SOCLi_TrashSocket(void) {
    int state = OS_DisableIrq();
    while (data_0219ec6c != 0) {
        SOCLi_CleanupSocket();
    }
    OS_RestoreIrq(state);
}
