#include "../game/cell_animation.h"
#include <nnsys/g2d_load.h>

#include "game/g2d_binary_file.h"
int G2d_UnpackPictureBlock(G2dBinaryFile *container, void **out)
{
    char *block = NNS_G2dFindBinaryBlock(container, 0x43484152);
    if (!block) { *out=0; return 0; }
    G2d_ResolvePictureData(block+8);
    *out=block+8;
    return 1;
}
