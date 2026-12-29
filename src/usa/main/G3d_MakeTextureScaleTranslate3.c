#include "../game/texture_matrices.h"
#include "../game/library_objects.h"

typedef long long s64;

void G3d_MakeTextureScaleTranslate3(int *matrix, G3dMatResult *result)
{
    int p, q, nb;
    matrix[0] = result->scaleS;
    matrix[5] = result->scaleT;
    matrix[1] = 0;
    nb = 0 - result->transT;
    p = (int)(((s64)result->transS * result->scaleS) >> 12);
    q = (int)(((s64)nb * result->scaleT) >> 12);
    matrix[12] = result->width * (0 - p) * 16;
    matrix[13] = (0 - result->height) * ((result->scaleT + q) - 0x1000) * 16;
    matrix[4] = 0;
}
