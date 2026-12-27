typedef long long s64;
struct M43 {
    int m[12];
};

void MTX_Concat43(struct M43 *left, struct M43 *right, struct M43 *out) {
    struct M43 tmp;
    struct M43 *dst = out;
    int x, y, z;
    int bx, by, bz;

    if (out == right) {
        dst = &tmp;
    }
    x = left->m[0];
    y = left->m[1];
    z = left->m[2];
    dst->m[0] = (int)(((s64)x * right->m[0] + (s64)y * right->m[3] + (s64)z * right->m[6]) >> 12);
    dst->m[1] = (int)(((s64)x * right->m[1] + (s64)y * right->m[4] + (s64)z * right->m[7]) >> 12);
    bx = right->m[2];
    by = right->m[5];
    bz = right->m[8];
    dst->m[2] = (int)(((s64)x * bx + (s64)y * by + (s64)z * bz) >> 12);
    x = left->m[3];
    y = left->m[4];
    z = left->m[5];
    dst->m[5] = (int)(((s64)x * bx + (s64)y * by + (s64)z * bz) >> 12);
    dst->m[4] = (int)(((s64)x * right->m[1] + (s64)y * right->m[4] + (s64)z * right->m[7]) >> 12);
    bx = right->m[0];
    by = right->m[3];
    bz = right->m[6];
    dst->m[3] = (int)(((s64)x * bx + (s64)y * by + (s64)z * bz) >> 12);
    x = left->m[6];
    y = left->m[7];
    z = left->m[8];
    dst->m[6] = (int)(((s64)x * bx + (s64)y * by + (s64)z * bz) >> 12);
    dst->m[7] = (int)(((s64)x * right->m[1] + (s64)y * right->m[4] + (s64)z * right->m[7]) >> 12);
    bx = right->m[2];
    by = right->m[5];
    bz = right->m[8];
    dst->m[8] = (int)(((s64)x * bx + (s64)y * by + (s64)z * bz) >> 12);
    x = left->m[9];
    y = left->m[10];
    z = left->m[11];
    dst->m[11] = (int)(right->m[11] + (((s64)x * bx + (s64)y * by + (s64)z * bz) >> 12));
    dst->m[10] = (int)(right->m[10] + (((s64)x * right->m[1] + (s64)y * right->m[4] + (s64)z *
        right->m[7]) >> 12));
    dst->m[9] = (int)(right->m[9] + (((s64)x * right->m[0] + (s64)y * right->m[3] + (s64)z *
        right->m[6]) >> 12));
    if (dst == &tmp) {
        *out = tmp;
    }
}
