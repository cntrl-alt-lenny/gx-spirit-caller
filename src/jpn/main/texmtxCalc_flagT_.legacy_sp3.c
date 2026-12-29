#include "../game/texture_matrices.h"
#include <nitro/fx_div.h>
#include "../game/library_objects.h"

typedef long long s64;

/* The texture matrix of a material without translation: scale and rotation. */
void texmtxCalc_flagT_(int texMtx[4][4], const G3dMatResult *material) {
    int w = material->width << 12;
    int h = material->height << 12;
    int a, b, c, sn;
    int ac, asn, bsn, bc;

    FX_DivAsync(h, w);
    c = material->rotCos;
    a = material->scaleS;
    sn = material->rotSin;
    b = material->scaleT;
    asn = (int)(((s64)a * sn) >> 12);
    ac = (int)(((s64)a * c) >> 12);
    bsn = (int)(((s64)b * sn) >> 12);
    bc = (int)(((s64)b * c) >> 12);
    texMtx[0][0] = ac;
    texMtx[1][1] = bc;
    texMtx[0][1] = ((0 - bsn) * FX_GetDivResult()) >> 12;
    FX_DivAsync(w, h);
    texMtx[3][0] = material->width * (material->scaleS - (asn + ac)) * 8;
    texMtx[3][1] = material->height * (((bsn - bc) - material->scaleT) + 0x2000) * 8;
    texMtx[1][0] = (asn * FX_GetDivResult()) >> 12;
}
