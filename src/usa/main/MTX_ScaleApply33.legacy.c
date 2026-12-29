#include "../game/matrix_ops.h"
#include <nitro/fx_mtx.h>

void MTX_ScaleApply33(const fx32 src[9], fx32 dst[9], fx32 x, fx32 y, fx32 z) {
    dst[0] = (int)(((s64)x * src[0]) >> 12);
    dst[1] = (int)(((s64)x * src[1]) >> 12);
    dst[2] = (int)(((s64)x * src[2]) >> 12);
    dst[3] = (int)(((s64)y * src[3]) >> 12);
    dst[4] = (int)(((s64)y * src[4]) >> 12);
    dst[5] = (int)(((s64)y * src[5]) >> 12);
    dst[6] = (int)(((s64)z * src[6]) >> 12);
    dst[7] = (int)(((s64)z * src[7]) >> 12);
    dst[8] = (int)(((s64)z * src[8]) >> 12);
}
