/* NNS_G3dGeSendDL: for count<0x100 (or data_021023bc==-1 sentinel), do a
 * plain word-blit via NNS_G3dGeBufferOP_N. Otherwise flag data_021a4744=1 and
 * dispatch to MI_SendGXCommandAsyncFast or MI_SendGXCommandAsync depending on
 * data_021a4748, both fed the same (data_021023bc, ptr, count,
 * &simpleUnlock_, &data_021a4744) argument set. */

#include <nnsys/g3d_ge.h>

extern int data_021023bc;
extern int data_021a4744;
extern int data_021a4748;

extern void simpleUnlock_(void);
extern void MI_SendGXCommandAsync(int a, void *b, int c, void *fn, int *flag_ptr);
extern void MI_SendGXCommandAsyncFast(int a, void *b, int c, void *fn, int *flag_ptr);

void NNS_G3dGeSendDL(void *ptr, unsigned int count)
{
    if (count < 0x100 || data_021023bc == -1) {
        NNS_G3dGeBufferOP_N(*(int *)ptr, (char *)ptr + 4, count / 4 - 1);
        return;
    }

    NNS_G3dGeFlushBuffer();
    data_021a4744 = 1;

    if (data_021a4748 != 0) {
        MI_SendGXCommandAsyncFast(data_021023bc, ptr, count, (void *)simpleUnlock_, &data_021a4744);
    } else {
        MI_SendGXCommandAsync(data_021023bc, ptr, count, (void *)simpleUnlock_, &data_021a4744);
    }
}
