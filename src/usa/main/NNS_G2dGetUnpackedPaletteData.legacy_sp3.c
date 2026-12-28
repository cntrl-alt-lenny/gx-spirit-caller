#include <nnsys/g2d_load.h>

typedef struct G2dBinaryFile {
    char pad[0xc];
    unsigned short off, count;
} G2dBinaryFile;

#include "game/sprite_palette.h"

extern void NNS_G2dUnpackNCL(SpritePalette *p);

int NNS_G2dGetUnpackedPaletteData(G2dBinaryFile *container, void **out) {
    char *block = NNS_G2dFindBinaryBlock(container, 0x504c5454);

    if (!block) {
        *out = 0;
        return 0;
    }
    NNS_G2dUnpackNCL((SpritePalette *)(block + 8));
    *out = block + 8;
    return 1;
}
