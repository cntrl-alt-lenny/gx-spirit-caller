typedef long long s64;
struct M44 {
    int m[16];
};

void MTX_Concat44(struct M44 *left, struct M44 *right, struct M44 *out) {
    struct M44 tmp;
    struct M44 *dst = out;
    int x, y, z, w;
    int bx, by, bz, bw;

    if (out == right) {
        dst = &tmp;
    }
    x = left->m[0];
    y = left->m[1];
    z = left->m[2];
    w = left->m[3];
    dst->m[0] = (int)(((s64)x * right->m[0] + (s64)y * right->m[4] + (s64)z * right->m[8] + (s64)w *
        right->m[12]) >> 12);
    dst->m[1] = (int)(((s64)x * right->m[1] + (s64)y * right->m[5] + (s64)z * right->m[9] + (s64)w *
        right->m[13]) >> 12);
    dst->m[3] = (int)(((s64)x * right->m[3] + (s64)y * right->m[7] + (s64)z * right->m[11] +
        (s64)w * right->m[15]) >> 12);
    bx = right->m[2];
    by = right->m[6];
    bz = right->m[10];
    bw = right->m[14];
    dst->m[2] = (int)(((s64)x * bx + (s64)y * by + (s64)z * bz + (s64)w * bw) >> 12);
    x = left->m[4];
    y = left->m[5];
    z = left->m[6];
    w = left->m[7];
    dst->m[6] = (int)(((s64)x * bx + (s64)y * by + (s64)z * bz + (s64)w * bw) >> 12);
    dst->m[5] = (int)(((s64)x * right->m[1] + (s64)y * right->m[5] + (s64)z * right->m[9] + (s64)w *
        right->m[13]) >> 12);
    dst->m[7] = (int)(((s64)x * right->m[3] + (s64)y * right->m[7] + (s64)z * right->m[11] +
        (s64)w * right->m[15]) >> 12);
    bx = right->m[0];
    by = right->m[4];
    bz = right->m[8];
    bw = right->m[12];
    dst->m[4] = (int)(((s64)x * bx + (s64)y * by + (s64)z * bz + (s64)w * bw) >> 12);
    x = left->m[8];
    y = left->m[9];
    z = left->m[10];
    w = left->m[11];
    dst->m[8] = (int)(((s64)x * bx + (s64)y * by + (s64)z * bz + (s64)w * bw) >> 12);
    dst->m[9] = (int)(((s64)x * right->m[1] + (s64)y * right->m[5] + (s64)z * right->m[9] + (s64)w *
        right->m[13]) >> 12);
    dst->m[11] = (int)(((s64)x * right->m[3] + (s64)y * right->m[7] + (s64)z * right->m[11] +
        (s64)w * right->m[15]) >> 12);
    bx = right->m[2];
    by = right->m[6];
    bz = right->m[10];
    bw = right->m[14];
    dst->m[10] = (int)(((s64)x * bx + (s64)y * by + (s64)z * bz + (s64)w * bw) >> 12);
    x = left->m[12];
    y = left->m[13];
    z = left->m[14];
    w = left->m[15];
    dst->m[14] = (int)(((s64)x * bx + (s64)y * by + (s64)z * bz + (s64)w * bw) >> 12);
    dst->m[13] = (int)(((s64)x * right->m[1] + (s64)y * right->m[5] + (s64)z * right->m[9] +
        (s64)w * right->m[13]) >> 12);
    dst->m[12] = (int)(((s64)x * right->m[0] + (s64)y * right->m[4] + (s64)z * right->m[8] +
        (s64)w * right->m[12]) >> 12);
    dst->m[15] = (int)(((s64)x * right->m[3] + (s64)y * right->m[7] + (s64)z * right->m[11] +
        (s64)w * right->m[15]) >> 12);
    if (dst == &tmp) {
        *out = tmp;
    }
}
