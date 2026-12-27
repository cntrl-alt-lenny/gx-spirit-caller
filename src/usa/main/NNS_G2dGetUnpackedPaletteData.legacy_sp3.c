#include <nnsys/g2d_load.h>

typedef struct {
    char pad[0xc];
    unsigned short off, count;
} Cont0207e7d8;

typedef struct {
    char pad[0xc];
    int f_c;
} state_c_t;

extern void NNS_G2dUnpackNCL(state_c_t *p);

int NNS_G2dGetUnpackedPaletteData(Cont0207e7d8 *container, void **out) {
    char *block = NNS_G2dFindBinaryBlock(container, 0x504c5454);

    if (!block) {
        *out = 0;
        return 0;
    }
    NNS_G2dUnpackNCL((state_c_t *)(block + 8));
    *out = block + 8;
    return 1;
}
