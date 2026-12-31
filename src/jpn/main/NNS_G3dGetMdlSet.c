#include "../game/model_resources.h"
#include "../game/library_objects.h"

/* The model block: the first block, whose offset follows the header. */
void *NNS_G3dGetMdlSet(G3dResFile *file) {
    int *blockOffsets = (int *)((char *)file + file->headerSize);

    return (char *)file + blockOffsets[0];
}
