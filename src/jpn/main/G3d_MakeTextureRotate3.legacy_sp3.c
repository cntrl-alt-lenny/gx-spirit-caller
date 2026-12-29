#include "../game/texture_matrices.h"
#include <nitro/fx_div.h>
#include "../game/library_objects.h"

/* The 4x4 texture matrix of a material that is only turned. The two divisions (height over width
 * and back) keep the turn square on a texture that is not. */
void G3d_MakeTextureRotate3(int *matrix, G3dMatResult *result) {
    int width = result->width << 12;
    int height = result->height << 12;
    int ratio;

    FX_DivAsync(height, width);

    matrix[0] = result->rotCos;
    matrix[5] = result->rotCos;

    ratio = FX_GetDivResult();
    matrix[1] = (result->rotSin * ratio) >> 12;

    FX_DivAsync(width, height);

    matrix[12] = (result->width * result->rotSin) << 4;
    matrix[13] = ((-(int)result->height) * (result->rotCos - 0x1000)) << 4;

    ratio = FX_GetDivResult();
    matrix[4] = ((-(int)result->rotSin) * ratio) >> 12;
}
