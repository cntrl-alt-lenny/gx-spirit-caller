#include "../game/texture_vram.h"
#include "../game/texture_region.h"

void NNSi_GfdSetTexNrmSearchArray(int a, int b, int c, int d, int e) {
    gGfdNormalTextureSearchOrder[0] = &gGfdFrmTexVramRegions + a;
    gGfdNormalTextureSearchOrder[1] = &gGfdFrmTexVramRegions + b;
    gGfdNormalTextureSearchOrder[2] = &gGfdFrmTexVramRegions + c;
    gGfdNormalTextureSearchOrder[3] = &gGfdFrmTexVramRegions + d;
    gGfdNormalTextureSearchOrder[4] = &gGfdFrmTexVramRegions + e;
}
