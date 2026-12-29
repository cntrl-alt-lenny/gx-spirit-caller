#include "../game/texture_matrices.h"
#include <nitro/fx_div.h>
#include "../game/library_objects.h"

typedef long long s64;

/* The texture matrix of a material with scale, rotation and translation. */
void texmtxCalc_flag_(int texMtx[4][4], const G3dMatResult *material) {
    int w = material->width << 12;
    int h = material->height << 12;

    FX_DivAsync(h, w);
    int b = (int)(((s64)material->scaleS * material->rotSin) >> 12);
    int a = (int)(((s64)material->scaleS * material->rotCos) >> 12);
    int c = (int)(((s64)material->scaleT * material->rotSin) >> 12);
    int e = (int)(((s64)material->scaleT * material->rotCos) >> 12);

    texMtx[0][0] = a;
    texMtx[1][1] = e;
    texMtx[0][1] = (-c * FX_GetDivResult()) >> 12;
    FX_DivAsync(w, h);
    texMtx[3][0] = material->width * (material->scaleS - (b + a)) * 8 -
                   material->width * (int)(((s64)material->scaleS * material->transS) >> 8);
    texMtx[3][1] = material->height * (c - e - material->scaleT + 0x2000) * 8 +
                   material->height * (int)(((s64)material->scaleT * material->transT) >> 8);
    texMtx[1][0] = (b * FX_GetDivResult()) >> 12;
}
