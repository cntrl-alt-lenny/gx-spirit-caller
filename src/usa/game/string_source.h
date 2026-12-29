/* game/string_source.h: a text that the C library's number readers take one character at a time.
 *
 * From our own matched code. */
#ifndef GAME_STRING_SOURCE_H_
#define GAME_STRING_SOURCE_H_

typedef int (*CharSource)(void *context, int ch, int action);

typedef struct StringSource {
    const char *cursor; /* 0x00 */
    int atEnd;          /* 0x04: a read has met the NUL */
} StringSource;

/* What a reader is asked to do. */
enum {
    READ_GET = 0,   /* the next character, or -1 at the end */
    READ_UNGET = 1, /* steps back over `ch`; after the end it only clears atEnd */
    READ_AT_END = 2 /* whether a read has met the end */
};

/* gErrno after a number that does not fit. */
#define ERRNO_OUT_OF_RANGE 0x22

extern int __StringRead(void *context, int ch, int action);
extern double __strtold(int max, CharSource read, void *ctx, int *consumed, int *overflow);
extern unsigned int __strtoul(int base, int limit, CharSource fn, void *src, int *consumed,
    int *negative, int *overflow);
extern int strtol(const char *str, char **endptr, int base);
extern int strtol10(char *str, char **out);
extern unsigned int strtoul(const char *str, char **endptr, int base);

#endif
