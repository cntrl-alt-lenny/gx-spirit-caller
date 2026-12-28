#include "nitro/vec.h"

void VEC_Add(const Vec3 *a, const Vec3 *b, Vec3 *result) {
    result->x = a->x + b->x;
    result->y = a->y + b->y;
    result->z = a->z + b->z;
}
