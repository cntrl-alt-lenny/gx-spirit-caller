#include <nitro/mi.h>

extern void *data_021024bc;
extern int data_021024c0;
extern void func_02094688(void *src, void *dst, int size);
extern void DGT_Hash2CalcHmac(void *output, int data, int size, void *key, int keySize);

int FSi_CompareDigest(unsigned int expected, int data, int size) {
    int hash[5];
    char ctx[0x40];
    unsigned int i;
    int *p;

    MI_CpuFill8(hash, 0, 0x14);
    func_02094688(data_021024bc, ctx, data_021024c0);
    DGT_Hash2CalcHmac(hash, data, size, ctx, data_021024c0);
    p = hash;
    for (i = 0; i < 0x14; i += 4, p++) {
        if (*p != *(int *)(expected + i)) {
            break;
        }
    }
    return i == 0x14 ? 1 : 0;
}
