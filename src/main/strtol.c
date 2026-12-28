#include "game/string_source.h"

extern unsigned int __strtoul(int base, int limit, int (*fn)(void *, int, int), void *src,
                              int *consumed, int *negative, int *overflow);
extern int __StringRead(void *context, int ch, int action);
extern int gErrno;

/* A signed number from a text; one that does not fit gives the nearest limit and sets gErrno. */
int strtol(const char *str, char **endptr, int base) {
    int consumed;
    int negative;
    int overflow;
    StringSource source;
    int value;

    source.cursor = str;
    source.atEnd = 0;

    value = __strtoul(base, 0x7fffffff, __StringRead, &source, &consumed, &negative, &overflow);

    if (endptr != 0) {
        *endptr = (char *)str + consumed;
    }

    if (overflow != 0
        || (negative == 0 && (unsigned int)value > 0x7fffffff)
        || (negative != 0 && (unsigned int)value > 0x80000000)) {
        int limit = negative != 0 ? (int)0x80000000 : 0x7fffffff;
        gErrno = ERRNO_OUT_OF_RANGE;
        return limit;
    }

    return negative != 0 ? -value : value;
}
