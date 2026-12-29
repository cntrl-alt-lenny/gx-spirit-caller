#include "../game/texture_matrices.h"
#include "../game/library_objects.h"

/* The 4x4 texture matrix of a material that is only moved. */
void G3d_MakeTextureTranslate2(int *matrix, G3dMatResult *result) {
    matrix[0] = 0x1000;
    matrix[5] = 0x1000;
    matrix[1] = 0;
    matrix[12] = (-result->transS * result->width) << 4;
    matrix[13] = (result->transT * result->height) << 4;
    matrix[4] = 0;
}
