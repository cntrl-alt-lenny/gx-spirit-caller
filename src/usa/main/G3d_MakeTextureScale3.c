#include "../game/texture_matrices.h"
#include "../game/library_objects.h"

/* The 4x4 texture matrix of a material that is only scaled. */
void G3d_MakeTextureScale3(int *matrix, G3dMatResult *result) {
    matrix[0] = result->scaleS;
    matrix[5] = result->scaleT;
    matrix[1] = 0;
    matrix[12] = 0;
    matrix[13] = (-result->height * (result->scaleT - 0x1000)) << 4;
    matrix[4] = 0;
}
