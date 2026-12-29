#include "../game/matrix_ops.h"
#include "nitro/vec.h"

#include <nitro/types.h>

/* result = left x right. An fx32 has 12 fraction bits: each difference of two products has 24 and
 * is rounded back to 12. */
void VEC_CrossProduct(Vec3 *left, Vec3 *right, Vec3 *result) {
    fx64 x = (fx64)left->y * right->z - (fx64)left->z * right->y;
    fx64 y = (fx64)left->z * right->x - (fx64)left->x * right->z;
    fx64 z = (fx64)left->x * right->y - (fx64)left->y * right->x;

    result->x = (int)((x + 0x800) >> 12);
    result->y = (int)((y + 0x800) >> 12);
    result->z = (int)((z + 0x800) >> 12);
}
