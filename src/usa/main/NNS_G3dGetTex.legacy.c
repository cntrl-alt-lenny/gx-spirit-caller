#include "../game/library_objects.h"

/* The texture block of a resource file: the only block of a 'BTX0' file, else the second block.
 * NULL for a file with one block of another kind. */
void *NNS_G3dGetTex(G3dResFile *file) {
    unsigned short headerSize = file->headerSize;
    unsigned short blockCount = file->blockCount;
    int *offsets = (int *)((char *)file + headerSize);

    if (blockCount != 1) {
        goto not_one;
    }
    if (file->signature == G3D_SIGNATURE_BTX0) {
        return (char *)file + offsets[0];
    }
    return 0;
not_one: /* an if block here does not match */
    return (char *)file + offsets[1];
}
