#include <nitro/fx_div.h>

typedef long long s64;
struct M43 {
    int m[12];
};
extern void FX_InvAsync(unsigned int x);
extern void MI_Copy48B(const void *pSrc, void *pDest);

int MTX_Inverse43(struct M43 *src, struct M43 *out) {
    struct M43 tmp;
    struct M43 *dst;
    int c0, c1, c2;
    int det, inv;
    int d0, d1, d2, d3;
    int e0, e1, e2, e3;

    if (src == out) {
        dst = &tmp;
    } else {
        dst = out;
    }
    c1 = (int)(((s64)src->m[4] * src->m[8] - (s64)src->m[5] * src->m[7] + 0x800) >> 12);
    c0 = (int)(((s64)src->m[3] * src->m[8] - (s64)src->m[5] * src->m[6] + 0x800) >> 12);
    c2 = (int)(((s64)src->m[3] * src->m[7] - (s64)src->m[4] * src->m[6] + 0x800) >> 12);
    det = (int)(((s64)src->m[0] * c1 - (s64)src->m[1] * c0 + (s64)src->m[2] * c2 + 0x800) >> 12);
    if (det == 0) {
        return -1;
    }
    FX_InvAsync(det);
    d0 = (int)(((s64)src->m[1] * src->m[8] - (s64)src->m[7] * src->m[2]) >> 12);
    d1 = (int)(((s64)src->m[1] * src->m[5] - (s64)src->m[4] * src->m[2]) >> 12);
    d2 = (int)(((s64)src->m[0] * src->m[8] - (s64)src->m[6] * src->m[2]) >> 12);
    d3 = (int)(((s64)src->m[0] * src->m[5] - (s64)src->m[3] * src->m[2]) >> 12);
    inv = FX_GetDivResult();
    e0 = -(int)(((s64)inv * d0) >> 12);
    e1 = (int)(((s64)inv * d1) >> 12);
    e2 = (int)(((s64)inv * d2) >> 12);
    e3 = (int)(((s64)inv * d3) >> 12);
    dst->m[0] = (int)(((s64)inv * c1) >> 12);
    dst->m[1] = e0;
    dst->m[2] = e1;
    dst->m[3] = -(int)(((s64)inv * c0) >> 12);
    dst->m[4] = e2;
    dst->m[5] = -e3;
    dst->m[6] = (int)(((s64)inv * c2) >> 12);
    dst->m[7] = -(int)(((s64)inv * (int)(((s64)src->m[0] * src->m[7] - (s64)src->m[6] *
        src->m[1]) >> 12)) >> 12);
    dst->m[8] = (int)(((s64)inv * (int)(((s64)src->m[0] * src->m[4] - (s64)src->m[3] * src->m[1]) >>
        12)) >> 12);
    dst->m[9] = -(int)(((s64)dst->m[0] * src->m[9] + (s64)dst->m[3] * src->m[10] + (s64)dst->m[6] *
        src->m[11]) >> 12);
    dst->m[10] = -(int)(((s64)dst->m[1] * src->m[9] + (s64)dst->m[4] * src->m[10] + (s64)dst->m[7] *
        src->m[11]) >> 12);
    dst->m[11] = -(int)(((s64)dst->m[2] * src->m[9] + (s64)dst->m[5] * src->m[10] + (s64)dst->m[8] *
        src->m[11]) >> 12);
    if (dst == &tmp) {
        MI_Copy48B(&tmp, out);
    }
    return 0;
}
