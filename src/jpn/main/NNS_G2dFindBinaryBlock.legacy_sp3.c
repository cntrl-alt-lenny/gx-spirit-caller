#include <nnsys/g2d_load.h>
#include "game/g2d_binary_file.h"

typedef struct {
    int key; /* +0x0 */
    int stride; /* +0x4 byte advance to next element */
} Elem0207e7d8;

void *NNS_G2dFindBinaryBlock(void *file, int key) {
    G2dBinaryFile *p = file;
    char *e = (char *)p + p->blockOff;
    unsigned short i, n;

    n = p->blockCount;
    for (i = 0; i < n; i++) {
        if (((Elem0207e7d8 *)e)->key == key) {
            return e;
        }
        e += ((Elem0207e7d8 *)e)->stride;
    }
    return 0;
}
