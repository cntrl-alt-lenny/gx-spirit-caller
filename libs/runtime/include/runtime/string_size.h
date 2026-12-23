/* runtime/string_size.h: length of a text and search for a letter.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef RUNTIME_STRING_SIZE_H_
#define RUNTIME_STRING_SIZE_H_

#ifdef __cplusplus
extern "C" {
#endif

int Strlen(const char *text);
char *Strchr(const char *text, int letter);

#ifdef __cplusplus
}
#endif

#endif
