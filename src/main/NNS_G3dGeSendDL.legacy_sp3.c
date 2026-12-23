/* NNS_G3dGeSendDL: for count<0x100 (or data_0210249c==-1 sentinel), do a
 * plain word-blit via NNS_G3dGeBufferOP_N. Otherwise flag data_021a4824=1 and
 * dispatch to MI_SendGXCommandAsyncFast or MI_SendGXCommandAsync depending on
 * data_021a4828, both fed the same (data_0210249c, ptr, count,
 * &simpleUnlock_, &data_021a4824) argument set. */

extern int data_0210249c;
extern int data_021a4824;
extern int data_021a4828;

extern int NNS_G3dGeBufferOP_N(int a, void *b, int c);
extern void simpleUnlock_(void);
extern void NNS_G3dGeFlushBuffer(void);
extern int MI_SendGXCommandAsync(int a, void *b, int c, void *fn, int *flag_ptr);
extern int MI_SendGXCommandAsyncFast(int a, void *b, int c, void *fn, int *flag_ptr);

int NNS_G3dGeSendDL(void *ptr, unsigned int count)
{
    if (count < 0x100)
        goto simple;
    if (data_0210249c == -1)
        goto simple;
    goto complex;

simple:
    return NNS_G3dGeBufferOP_N(*(int *)ptr, (char *)ptr + 4, count / 4 - 1);

complex:
    NNS_G3dGeFlushBuffer();
    data_021a4824 = 1;

    if (data_021a4828 != 0)
        return MI_SendGXCommandAsyncFast(data_0210249c, ptr, count, (void *)simpleUnlock_, &data_021a4824);

    return MI_SendGXCommandAsync(data_0210249c, ptr, count, (void *)simpleUnlock_, &data_021a4824);
}
