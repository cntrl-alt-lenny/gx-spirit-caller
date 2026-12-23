/* nitro/std.h: the SDK's own text functions.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NITRO_STD_H_
#define NITRO_STD_H_

#ifdef __cplusplus
extern "C" {
#endif

char *STD_CopyString(char *dst, const char *src);

#ifdef __cplusplus
}
#endif

#endif
