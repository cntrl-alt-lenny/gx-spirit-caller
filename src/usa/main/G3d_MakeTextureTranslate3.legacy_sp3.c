#include "../game/texture_matrices.h"
#include "../game/library_objects.h"

void G3d_MakeTextureTranslate3(int *matrix, G3dMatResult *result)
{
    int a, b;
    unsigned short w, h;
    matrix[0] = 0x1000;
    matrix[5] = 0x1000;
    matrix[1] = 0;
    a = result->transS;
    w = result->width;
    b = result->transT;
    matrix[12] = w * (0 - a) * 16;
    h = result->height; b = -b;
    matrix[13] = (0 - h) * b * 16;
    matrix[4] = 0;
}
