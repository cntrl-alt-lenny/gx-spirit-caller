#include <nnsys/g2d_load.h>

#include "../game/library_objects.h"

extern void NNS_G2dUnpackNCE(G2dCellBank *cellBank);

/* Unpacks the cell bank of a loaded file and gives it out; 0 if the file has none. */
int NNS_G2dGetUnpackedCellBank(void *file, G2dCellBank **cellBank) {
    char *block = NNS_G2dFindBinaryBlock(file, 0x4345424b); /* 'CEBK' */

    if (!block) {
        *cellBank = 0;
        return 0;
    }
    NNS_G2dUnpackNCE((G2dCellBank *)(block + 8));
    *cellBank = (G2dCellBank *)(block + 8);
    return 1;
}
