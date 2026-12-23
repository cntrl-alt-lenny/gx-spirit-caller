#include <nitro/mi.h>

extern void *data_021023dc;
extern int data_021023e0;
extern void func_02094688(void *src, void *dst, int size);
extern void DGT_Hash2CalcHmac(void *out, int a1, int a2, void *ctx, int size);

int FSi_CompareDigest(unsigned int expected, int a1, int a2) {
    int hash[5];
    char ctx[0x40];
    unsigned int i;
    int *p;
    MI_CpuFill8(hash, 0, 0x14);
    func_02094688(data_021023dc, ctx, data_021023e0);
    DGT_Hash2CalcHmac(hash, a1, a2, ctx, data_021023e0);
    p = hash;
    for (i = 0; i < 0x14; i += 4, p++) {
        if (*p != *(int *)(expected + i)) {
            break;
        }
    }
    return i == 0x14 ? 1 : 0;
}
