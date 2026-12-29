#include <nitro/mi.h>

extern void *gFsDigestHmacKeyPointer;
extern int gFsDigestKeySize;
extern void MI_CpuCopyBytes(void *src, void *dst, int size);
extern void DGT_Hash2CalcHmac(unsigned char *output, const unsigned char *data, int size,
    const unsigned char *key, int keySize);

int FSi_CompareDigest(const unsigned long *expected, const unsigned char *data, int size) {
    union {
        unsigned long words[5];
        unsigned char bytes[0x14];
    } hash;
    unsigned char ctx[0x40];
    unsigned int i;
    unsigned long *p;
    unsigned int address = (unsigned int)expected;

    MI_CpuFill8(hash.bytes, 0, 0x14);
    MI_CpuCopyBytes(gFsDigestHmacKeyPointer, ctx, gFsDigestKeySize);
    DGT_Hash2CalcHmac(hash.bytes, data, size, ctx, gFsDigestKeySize);
    p = hash.words;
    for (i = 0; i < 0x14; i += 4, p++) {
        if (*p != *(const unsigned long *)(address + i)) {
            break;
        }
    }
    return i == 0x14 ? 1 : 0;
}
