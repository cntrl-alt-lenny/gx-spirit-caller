#include <nitro/fx_mtx.h>

extern void MTX_ScaleApply33(const fx32 src[9], fx32 dst[9], fx32 x, fx32 y, fx32 z);

/* dst = src with its three axes scaled by x, y and z; the translation stays as it is. */
void MTX_ScaleApply43(const MtxFx43 *src, MtxFx43 *dst, fx32 x, fx32 y, fx32 z) {
    MTX_ScaleApply33(src->m, dst->m, x, y, z);
    dst->m[9] = src->m[9];
    dst->m[10] = src->m[10];
    dst->m[11] = src->m[11];
}
