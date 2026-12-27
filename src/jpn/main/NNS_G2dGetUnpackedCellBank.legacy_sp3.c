#include <nnsys/g2d_load.h>

typedef struct {
    char pad[0xc];
    unsigned short off, count;
} Cont0207e7d8;

typedef struct {
    unsigned short count, flags;
    int entries;
    int unk8;
    int names;
    int unk10;
    int extra;
} Bank;

extern void NNS_G2dUnpackNCE(Bank *bank);

int NNS_G2dGetUnpackedCellBank(Cont0207e7d8 *container, void **out) {
    char *block = NNS_G2dFindBinaryBlock(container, 0x4345424b);

    if (!block) {
        *out = 0;
        return 0;
    }
    NNS_G2dUnpackNCE((Bank *)(block + 8));
    *out = block + 8;
    return 1;
}
