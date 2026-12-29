#include "../game/texture_matrices.h"
#include <nitro/fx_div.h>
#include "../game/library_objects.h"

typedef long long s64;

void G3d_MakeTextureScaleRotateTranslate3(int *matrix, G3dMatResult *result)
{
    int w = result->width << 12;
    int h = result->height << 12;
    int xs, yc;
    int x, y, sn, c;
    s64 a, b;
    int t;
    FX_DivAsync(h, w);
    c = result->rotCos;
    x = result->scaleS;
    sn = result->rotSin;
    y = result->scaleT;
    matrix[0] = (s64)x * c >> 12;
    xs = (s64)x * sn >> 12;
    yc = (s64)y * c >> 12;
    matrix[5] = yc;
    matrix[1] = ((int)((s64)y * sn >> 12) * FX_GetDivResult()) >> 12;
    FX_DivAsync(w, h);
    b = ((s64)result->transS * result->rotCos + (s64)result->transT * result->rotSin) >> 12;
    a = ((s64)result->transS * result->rotSin - (s64)result->transT * result->rotCos) >> 12;
    t = yc + (int)((a * result->scaleT) >> 12) - 0x1000;
    matrix[12] = (result->width * (xs - (int)((b * result->scaleS) >> 12))) << 4;
    matrix[13] = (-result->height * t) << 4;
    matrix[4] = (-xs * FX_GetDivResult()) >> 12;
}
