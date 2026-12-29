#include "../game/model_resources.h"
#include "../game/library_objects.h"

/* The model block: the first block, whose offset follows the header. */
void *NNS_G3dGetMdlSet(G3dResFile *file) {
    unsigned short headerSize = file->headerSize;
    int blockOffset = *(int *)((char *)file + headerSize);

    return (char *)file + blockOffset;
}
