/* gNNS_G2dCopySpriteFuncs: how NNS_G2dApplyOamManagerToHW copies sprites to the memory of each screen. */
#include <nitro/mi.h>

typedef void CopySprites(const void *src, unsigned int offset, unsigned int size);

extern CopySprites G2d_CopyMainSpriteAttributes;
extern CopySprites G2d_CopySubSpriteAttributes;

CopySprites *gNNS_G2dCopySpriteFuncs[5] = {
    G2d_CopyMainSpriteAttributes,
    G2d_CopySubSpriteAttributes,
};
