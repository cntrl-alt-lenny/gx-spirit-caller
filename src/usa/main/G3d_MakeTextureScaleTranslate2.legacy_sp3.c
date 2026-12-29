#include "../game/texture_matrices.h"
#include "../game/library_objects.h"

typedef long long s64;

void G3d_MakeTextureScaleTranslate2(int *matrix, G3dMatResult *result)
{
    int t;
    int u;
    unsigned short w;
    unsigned short h;
    matrix[0] = result->scaleS;
    matrix[5] = result->scaleT;
    matrix[1] = 0;
    w = result->width;
    h = result->height;
    t = ((0 - w) << 11) - result->transS * w;
    u = result->transT * h + ((0 - h) << 11);
    matrix[12] = (int)(((s64)result->scaleS * t) >> 8) + (w << 15);
    matrix[13] = (int)(((s64)result->scaleT * u) >> 8) + (result->height << 15);
    matrix[4] = 0;
}
