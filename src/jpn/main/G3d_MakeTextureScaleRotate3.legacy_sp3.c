#include "../game/texture_matrices.h"
#include <nitro/fx_div.h>
#include "../game/library_objects.h"

typedef long long s64;

void G3d_MakeTextureScaleRotate3(int *matrix, G3dMatResult *result)
{
    int w = result->width << 12;
    int h = result->height << 12;
    int a, b, c, sn;
    int ac, asn, bc, bsn;
    FX_DivAsync(h, w);
    c = result->rotCos;
    a = result->scaleS;
    sn = result->rotSin;
    b = result->scaleT;
    ac = (int)(((s64)a * c) >> 12);
    asn = (int)(((s64)a * sn) >> 12);
    bc = (int)(((s64)b * c) >> 12);
    bsn = (int)(((s64)b * sn) >> 12);
    matrix[0] = ac;
    matrix[5] = bc;
    matrix[1] = (bsn * FX_GetDivResult()) >> 12;
    FX_DivAsync(w, h);
    matrix[12] = result->width * asn * 16;
    matrix[13] = (0 - result->height) * (bc - 0x1000) * 16;
    matrix[4] = ((0 - asn) * FX_GetDivResult()) >> 12;
}
