#include <nnsys/g2d_load.h>
#include "game/g2d_binary_file.h"

void *NNS_G2dFindBinaryBlock(void *file, int key) {
    G2dBinaryFile *p = file;
    char *e = (char *)p + p->blockOff;
    unsigned short i, n;

    n = p->blockCount;
    for (i = 0; i < n; i++) {
        if (((G2dBlockHeader *)e)->tag == key) {
            return e;
        }
        e += ((G2dBlockHeader *)e)->size;
    }
    return 0;
}
