/* nitro/vec.h: vectors of three fixed-point numbers.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NITRO_VEC_H_
#define NITRO_VEC_H_

#ifdef __cplusplus
extern "C" {
#endif

void VEC_Subtract(const void *a, const void *b, void *result);
void VEC_Normalize(const void *vector, void *result);

#ifdef __cplusplus
}
#endif

#endif
