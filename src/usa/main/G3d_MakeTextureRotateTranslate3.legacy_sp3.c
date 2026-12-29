#include "../game/texture_matrices.h"
#include <nitro/fx_div.h>
#include "../game/library_objects.h"

typedef long long s64;

void G3d_MakeTextureRotateTranslate3(int *matrix, G3dMatResult *result)
{
    int w = result->width << 12;
    int h = result->height << 12;
    int u, v;
    FX_DivAsync(h, w);
    matrix[0] = result->rotCos;
    matrix[5] = result->rotCos;
    matrix[1] = (result->rotSin * FX_GetDivResult()) >> 12;
    FX_DivAsync(w, h);
    u = (int)(((s64)result->transS * result->rotCos + (s64)result->transT * result->rotSin) >> 12);
    v = (int)(((s64)result->transS * result->rotSin - (s64)result->transT * result->rotCos) >> 12);
    matrix[12] = result->width * (result->rotSin - u) * 16;
    matrix[13] = (0 - result->height) * ((result->rotCos + v) - 0x1000) * 16;
    matrix[4] = ((0 - result->rotSin) * FX_GetDivResult()) >> 12;
}
