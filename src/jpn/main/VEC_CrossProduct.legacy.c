typedef long long s64;
struct Vec {
    int x, y, z;
};

void VEC_CrossProduct(struct Vec *left, struct Vec *right, struct Vec *out) {
    s64 x = (s64)left->y * right->z - (s64)left->z * right->y;
    s64 y = (s64)left->z * right->x - (s64)left->x * right->z;
    s64 z = (s64)left->x * right->y - (s64)left->y * right->x;

    out->x = (int)((x + 0x800) >> 12);
    out->y = (int)((y + 0x800) >> 12);
    out->z = (int)((z + 0x800) >> 12);
}
