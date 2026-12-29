#include "../game/texture_matrices.h"
#include <nitro/fx_div.h>
#include "../game/library_objects.h"

/* The texture matrix of a material without translation whose scale is one: rotation only. */
void texmtxCalc_flagTS_(int texMtx[4][4], const G3dMatResult *material) {
    int w = material->width << 12;
    int h = material->height << 12;

    FX_DivAsync(h, w);
    texMtx[0][0] = material->rotCos;
    texMtx[1][1] = material->rotCos;
    texMtx[0][1] = (-material->rotSin * FX_GetDivResult()) >> 12;
    FX_DivAsync(w, h);
    texMtx[3][0] = material->width * (-(material->rotSin + material->rotCos) + 0x1000u) * 8;
    texMtx[3][1] = material->height * ((material->rotSin - material->rotCos) + 0x1000) * 8;
    texMtx[1][0] = (material->rotSin * FX_GetDivResult()) >> 12;
}
