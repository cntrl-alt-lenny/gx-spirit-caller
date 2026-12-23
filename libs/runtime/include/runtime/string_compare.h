/* runtime/string_compare.h: comparing and searching text.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef RUNTIME_STRING_COMPARE_H_
#define RUNTIME_STRING_COMPARE_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Our definitions compare unsigned bytes, and most callers pass them. */
int strcmp(const unsigned char *a, const unsigned char *b);
int strncmp(const unsigned char *a, const unsigned char *b, unsigned int size);
unsigned char *strstr(unsigned char *text, const unsigned char *part);

#ifdef __cplusplus
}
#endif

#endif
