#include <nitro/os_irq.h>
#include <nnsys/fnd.h>

typedef int OSIntrMode;
extern char gSndStreamFreeCommandBuffers[];

struct StreamCommand;
void FreeCommandBuffer(struct StreamCommand *buffer) {
    OSIntrMode old = OS_DisableIrq();
    NNS_FndAppendListObject(gSndStreamFreeCommandBuffers, buffer);
    OS_RestoreIrq(old);
}
