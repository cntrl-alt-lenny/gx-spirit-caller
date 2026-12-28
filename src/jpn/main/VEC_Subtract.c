#include "nitro/vec.h"

void VEC_Subtract(const Vec3 *left, const Vec3 *right, Vec3 *result) {
    result->x = left->x - right->x;
    result->y = left->y - right->y;
    result->z = left->z - right->z;
}
