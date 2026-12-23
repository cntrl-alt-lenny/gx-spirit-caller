/* runtime/stdio.h: text and numbers, C library.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef RUNTIME_STDIO_H_
#define RUNTIME_STDIO_H_

#ifdef __cplusplus
extern "C" {
#endif

int sprintf(char *dst, const char *format, ...);
int atol(const char *text);

#ifdef __cplusplus
}
#endif

#endif
