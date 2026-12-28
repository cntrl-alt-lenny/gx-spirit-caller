#include <nnsys/g2d_load.h>

typedef struct G2dBinaryFile {
    char pad[0xc];
    unsigned short off, count;
} G2dBinaryFile;

extern void NNS_G2dUnpackNAN(void *bank);

struct AnimationBank;
int GetUnpackedAnimBankImpl_(G2dBinaryFile *container, struct AnimationBank **out) {
    char *block = NNS_G2dFindBinaryBlock(container, 0x41424e4b);

    if (!block) {
        *out = 0;
        return 0;
    }
    NNS_G2dUnpackNAN(block + 8);
    *out = (struct AnimationBank *)(block + 8);
    return 1;
}
