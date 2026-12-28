/* NNS_G3dGeSendDL: for count<0x100 (or gGxDmaChannel==-1 sentinel), do a
 * plain word-blit via NNS_G3dGeBufferOP_N. Otherwise flag gNNS_G3dGeIsSendingDL=1 and
 * dispatch to MI_SendGXCommandAsyncFast or MI_SendGXCommandAsync depending on
 * gNNS_G3dGeSendDLFast, both fed the same (gGxDmaChannel, ptr, count,
 * &simpleUnlock_, &gNNS_G3dGeIsSendingDL) argument set. */
#include <nnsys/g3d_ge.h>

extern int gGxDmaChannel;
extern int gNNS_G3dGeIsSendingDL;
extern int gNNS_G3dGeSendDLFast;
extern void simpleUnlock_(int *p);
extern void MI_SendGXCommandAsync(int channel, void *src, int size, void *callback, int *flag_ptr);
extern void MI_SendGXCommandAsyncFast(int channel, void *source, unsigned int size, void *callback,
        int *flag_ptr);

void NNS_G3dGeSendDL(void *ptr, unsigned int count) {
    if (count < 0x100 || gGxDmaChannel == -1) {
        NNS_G3dGeBufferOP_N(*(int *)ptr, (char *)ptr + 4, count / 4 - 1);
        return;
    }
    NNS_G3dGeFlushBuffer();
    gNNS_G3dGeIsSendingDL = 1;
    if (gNNS_G3dGeSendDLFast != 0) {
        MI_SendGXCommandAsyncFast(gGxDmaChannel, ptr, count, (void *)simpleUnlock_, &gNNS_G3dGeIsSendingDL);
    } else {
        MI_SendGXCommandAsync(gGxDmaChannel, ptr, count, (void *)simpleUnlock_, &gNNS_G3dGeIsSendingDL);
    }
}
