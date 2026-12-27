typedef long long s64;
struct Vec {
    int x, y, z;
};

int VEC_DotProduct(struct Vec *left, struct Vec *right) {
    s64 t = (s64)left->x * right->x + (s64)left->y * right->y + (s64)left->z * right->z;

    return (int)((t + 0x800) >> 12);
}
