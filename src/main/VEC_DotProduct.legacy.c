typedef long long s64;
#include <nitro/vec.h>

int VEC_DotProduct(Vec3 *left, Vec3 *right) {
    s64 t = (s64)left->x * right->x + (s64)left->y * right->y + (s64)left->z * right->z;

    return (int)((t + 0x800) >> 12);
}
