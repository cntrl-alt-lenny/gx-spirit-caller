#include "../game/texture_matrices.h"
#include <nitro/fx_div.h>
#include "../game/library_objects.h"

/* The texture matrix of a material whose scale is one: rotation and translation only. */
void texmtxCalc_flagS_(int texMtx[4][4], const G3dMatResult *material) {
    int width = material->width << 12;
    int height = material->height << 12;

    FX_DivAsync(height, width);
    texMtx[0][0] = material->rotCos;
    texMtx[1][1] = material->rotCos;
    texMtx[0][1] = ((0 - material->rotSin) * FX_GetDivResult()) >> 12;
    FX_DivAsync(width, height);
    int sum = material->rotSin + material->rotCos;

    sum = -sum; /* in one expression, the bytes differ */
    texMtx[3][0] = material->width * (sum + 0x1000) * 8 - material->transS * material->width * 16;
    texMtx[3][1] = material->height * ((material->rotSin - material->rotCos) + 0x1000) * 8 +
                   material->transT * material->height * 16;
    texMtx[1][0] = (material->rotSin * FX_GetDivResult()) >> 12;
}
