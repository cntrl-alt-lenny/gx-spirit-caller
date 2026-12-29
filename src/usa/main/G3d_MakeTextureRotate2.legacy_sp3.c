#include "../game/texture_matrices.h"
#include <nitro/fx_div.h>
#include "../game/library_objects.h"

typedef long long s64;

void G3d_MakeTextureRotate2(int *matrix, G3dMatResult *result)
{
    int w = result->width << 12;
    int h = result->height << 12;
    int x, y;
    FX_DivAsync(h, w);
    matrix[0] = result->rotCos;
    matrix[5] = result->rotCos;
    matrix[1] = (result->rotSin * FX_GetDivResult()) >> 12;
    FX_DivAsync(w, h);
    x = (0 - result->width) << 11;
    y = (0 - result->height) << 11;
    matrix[12] = (int)(((s64)result->rotCos * x - (s64)result->rotSin * y) >> 8)
        + (result->width << 15);
    matrix[13] = (int)(((s64)result->rotSin * x + (s64)result->rotCos * y) >> 8)
        + (result->height << 15);
    matrix[4] = ((0 - result->rotSin) * FX_GetDivResult()) >> 12;
}
