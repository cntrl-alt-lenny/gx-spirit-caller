#include "../game/matrix_ops.h"

void MTX_ScaleApply22(int *in, int *out, int m01, int m23) {
    out[0] = (int)(((long long)m01 * in[0]) >> 12);
    out[1] = (int)(((long long)m01 * in[1]) >> 12);
    out[2] = (int)(((long long)m23 * in[2]) >> 12);
    out[3] = (int)(((long long)m23 * in[3]) >> 12);
}
