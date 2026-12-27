/* NNS_G3dGeSendDL: for count<0x100 (or gGxDmaChannel==-1 sentinel), do a
 * plain word-blit via NNS_G3dGeBufferOP_N. Otherwise flag data_021a4824=1 and
 * dispatch to MI_SendGXCommandAsyncFast or MI_SendGXCommandAsync depending on
 * data_021a4828, both fed the same (gGxDmaChannel, ptr, count,
 * &simpleUnlock_, &data_021a4824) argument set. */
#include <nnsys/g3d_ge.h>

extern int gGxDmaChannel;
extern int data_021a4824;
extern int data_021a4828;
extern void simpleUnlock_(int *p);
extern void MI_SendGXCommandAsync(int channel, void *src, int size, void *callback, int *flag_ptr);
extern void MI_SendGXCommandAsyncFast(int channel, void *source, int size, void *callback,
        int *flag_ptr);

void NNS_G3dGeSendDL(void *ptr, unsigned int count) {
    if (count < 0x100 || gGxDmaChannel == -1) {
        NNS_G3dGeBufferOP_N(*(int *)ptr, (char *)ptr + 4, count / 4 - 1);
        return;
    }
    NNS_G3dGeFlushBuffer();
    data_021a4824 = 1;
    if (data_021a4828 != 0) {
        MI_SendGXCommandAsyncFast(gGxDmaChannel, ptr, count, (void *)simpleUnlock_, &data_021a4824);
    } else {
        MI_SendGXCommandAsync(gGxDmaChannel, ptr, count, (void *)simpleUnlock_, &data_021a4824);
    }
}
