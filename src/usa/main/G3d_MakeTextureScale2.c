#include "../game/texture_matrices.h"
#include "../game/library_objects.h"

void G3d_MakeTextureScale2(int *matrix, G3dMatResult *result)
{
    matrix[0] = result->scaleS;
    matrix[5] = result->scaleT;
    matrix[1] = 0;
    matrix[12] = (0x1000 - result->scaleS) * result->width * 8;
    matrix[13] = (0x1000 - result->scaleT) * result->height * 8;
    matrix[4] = 0;
}
