#include <nitro/os_irq.h>

typedef int OSIntrMode;
extern void NNS_FndAppendListObject(void *g, int a0);
extern char data_021a5844[];
void FreeCommandBuffer(int a0) {
    OSIntrMode old = OS_DisableIrq();
    NNS_FndAppendListObject(data_021a5844, a0);
    OS_RestoreIrq(old);
}
