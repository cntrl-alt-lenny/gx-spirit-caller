/* Use a temporary matrix when the output overlaps an input. */
#include "../game/object3d.h"

#define MUL(a,b) ((int)(((long long)(a) * (b)) >> 12))

void Object3d_MultiplyMatrices(Matrix43 *a, Matrix43 *b, Matrix43 *dst) {
    Matrix43 tmp;
    Matrix43 *out = (dst == a || dst == b) ? &tmp : dst;

    out->m[0] = MUL(a->m[0], b->m[0]) + MUL(a->m[3], b->m[1]) + MUL(a->m[6], b->m[2]);
    out->m[1] = MUL(a->m[1], b->m[0]) + MUL(a->m[4], b->m[1]) + MUL(a->m[7], b->m[2]);
    out->m[2] = MUL(a->m[2], b->m[0]) + MUL(a->m[5], b->m[1]) + MUL(a->m[8], b->m[2]);
    out->m[3] = MUL(a->m[0], b->m[3]) + MUL(a->m[3], b->m[4]) + MUL(a->m[6], b->m[5]);
    out->m[4] = MUL(a->m[1], b->m[3]) + MUL(a->m[4], b->m[4]) + MUL(a->m[7], b->m[5]);
    out->m[5] = MUL(a->m[2], b->m[3]) + MUL(a->m[5], b->m[4]) + MUL(a->m[8], b->m[5]);
    out->m[6] = MUL(a->m[0], b->m[6]) + MUL(a->m[3], b->m[7]) + MUL(a->m[6], b->m[8]);
    out->m[7] = MUL(a->m[1], b->m[6]) + MUL(a->m[4], b->m[7]) + MUL(a->m[7], b->m[8]);
    out->m[8] = MUL(a->m[2], b->m[6]) + MUL(a->m[5], b->m[7]) + MUL(a->m[8], b->m[8]);
    out->m[9] = MUL(a->m[0], b->m[9]) + MUL(a->m[3], b->m[10]) + MUL(a->m[6], b->m[11]) + a->m[9];
    out->m[10] = MUL(a->m[1], b->m[9]) + MUL(a->m[4], b->m[10]) + MUL(a->m[7], b->m[11]) + a->m[10];
    out->m[11] = MUL(a->m[2], b->m[9]) + MUL(a->m[5], b->m[10]) + MUL(a->m[8], b->m[11]) + a->m[11];
    if (out == &tmp) {
        *dst = tmp;
    }
}
