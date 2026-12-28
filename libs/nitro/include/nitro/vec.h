/* nitro/vec.h: vectors of three fixed-point numbers.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NITRO_VEC_H_
#define NITRO_VEC_H_

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Vec3 {
    int x, y, z;
} Vec3;

void VEC_Subtract(const Vec3 *left, const Vec3 *right, Vec3 *result);
void VEC_Normalize(const Vec3 *vector, Vec3 *result);

#ifdef __cplusplus
}
#endif

#endif
