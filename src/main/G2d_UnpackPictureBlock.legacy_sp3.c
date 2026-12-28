#include <nnsys/g2d_load.h>

typedef struct { char pad[0xc]; unsigned short off,count; } Cont0207e7d8;
extern void G2d_ResolvePictureData(void *p);
int G2d_UnpackPictureBlock(Cont0207e7d8 *container, void **out)
{
    char *block = NNS_G2dFindBinaryBlock(container, 0x43484152);
    if (!block) { *out=0; return 0; }
    G2d_ResolvePictureData(block+8);
    *out=block+8;
    return 1;
}
