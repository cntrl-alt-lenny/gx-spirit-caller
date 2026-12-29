#include "../game/texture_matrices.h"
#include <nitro/fx_div.h>
#include "../game/library_objects.h"

typedef long long s64;

void G3d_MakeTextureRotateTranslate2(int *matrix, G3dMatResult *result)
{
    int x = result->width << 12;
    int y = result->height << 12;
    int t;
    int u;
    int w;
    int h;
    FX_DivAsync(y, x);
    matrix[0] = result->rotCos;
    matrix[5] = result->rotCos;
    matrix[1] = (result->rotSin * FX_GetDivResult()) >> 12;
    FX_DivAsync(x, y);
    w = result->width;
    h = result->height;
    u = result->transT * h + ((0 - h) << 11);
    t = ((0 - w) << 11) - result->transS * w;
    matrix[12] = (int)(((s64)result->rotCos * t - (s64)result->rotSin * u) >> 8) + (w << 15);
    matrix[13] = (int)(((s64)result->rotSin * t + (s64)result->rotCos * u) >> 8)
        + (result->height << 15);
    matrix[4] = ((0 - result->rotSin) * FX_GetDivResult()) >> 12;
}
