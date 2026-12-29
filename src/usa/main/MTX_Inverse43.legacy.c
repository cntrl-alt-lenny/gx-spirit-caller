#include "../game/matrix_ops.h"
#include "../game/runtime_math.h"
#include <nitro/fx_div.h>
#include <nitro/fx_mtx.h>

extern void MI_Copy48B(const void *src, void *dst);

/* a * b in fixed point, and the determinant of a, b over c, d. The ROUNDED one goes to the nearest
 * value, the others cut off. */
#define MUL(a, b) ((int)(((s64)(a) * (b)) >> 12))
#define DET(a, b, c, d) ((int)(((s64)(a) * (d) - (s64)(b) * (c)) >> 12))
#define DET_ROUNDED(a, b, c, d) ((int)(((s64)(a) * (d) - (s64)(b) * (c) + 0x800) >> 12))

/* Writes the inverse of src to dst, which may be the same matrix. Returns 0, or -1 when the
 * determinant rounds to 0. minorRC is the determinant of what is left without row R and column
 * C. */
int MTX_Inverse43(const MtxFx43 *src, MtxFx43 *dst) {
    MtxFx43 tmp;
    MtxFx43 *out;
    int minor00, minor01, minor02;
    int det, inv;
    int minor10, minor20, minor11, minor21;
    int m1, m2, m4, m5;

    if (src == dst) {
        out = &tmp;
    } else {
        out = dst;
    }
    minor00 = DET_ROUNDED(src->m[4], src->m[5], src->m[7], src->m[8]);
    minor01 = DET_ROUNDED(src->m[3], src->m[5], src->m[6], src->m[8]);
    minor02 = DET_ROUNDED(src->m[3], src->m[4], src->m[6], src->m[7]);
    det = (int)(((s64)src->m[0] * minor00 - (s64)src->m[1] * minor01 + (s64)src->m[2] * minor02 +
        0x800) >> 12);
    if (det == 0) {
        return -1;
    }
    FX_InvAsync(det);
    minor10 = DET(src->m[1], src->m[7], src->m[2], src->m[8]);
    minor20 = DET(src->m[1], src->m[4], src->m[2], src->m[5]);
    minor11 = DET(src->m[0], src->m[6], src->m[2], src->m[8]);
    minor21 = DET(src->m[0], src->m[3], src->m[2], src->m[5]);
    inv = FX_GetDivResult();
    m1 = -MUL(inv, minor10);
    m2 = MUL(inv, minor20);
    m4 = MUL(inv, minor11);
    m5 = MUL(inv, minor21);
    out->m[0] = MUL(inv, minor00);
    out->m[1] = m1;
    out->m[2] = m2;
    out->m[3] = -MUL(inv, minor01);
    out->m[4] = m4;
    out->m[5] = -m5;
    out->m[6] = MUL(inv, minor02);
    out->m[7] = -MUL(inv, DET(src->m[0], src->m[6], src->m[1], src->m[7]));
    out->m[8] = MUL(inv, DET(src->m[0], src->m[3], src->m[1], src->m[4]));
    /* the translation, turned by the new matrix */
    out->m[9] = -(int)(((s64)out->m[0] * src->m[9] + (s64)out->m[3] * src->m[10] +
        (s64)out->m[6] * src->m[11]) >> 12);
    out->m[10] = -(int)(((s64)out->m[1] * src->m[9] + (s64)out->m[4] * src->m[10] +
        (s64)out->m[7] * src->m[11]) >> 12);
    out->m[11] = -(int)(((s64)out->m[2] * src->m[9] + (s64)out->m[5] * src->m[10] +
        (s64)out->m[8] * src->m[11]) >> 12);
    if (out == &tmp) {
        MI_Copy48B(&tmp, dst);
    }
    return 0;
}
