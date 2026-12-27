#include <nitro/os_irq.h>

typedef int OSIntrMode;
extern void NNS_FndAppendListObject(void *list, int object);
extern char data_021a5844[];

void FreeCommandBuffer(int buffer) {
    OSIntrMode old = OS_DisableIrq();
    NNS_FndAppendListObject(data_021a5844, buffer);
    OS_RestoreIrq(old);
}
