#include "../game/runtime_data.h"
#include "../game/string_source.h"

/* An unsigned number from a text; one that does not fit gives all ones and sets gErrno. */
unsigned int strtoul(const char *str, char **endptr, int base) {
    int consumed;
    int negative;
    int overflow;
    StringSource source;
    unsigned int value;

    source.cursor = str;
    source.atEnd = 0;
    value = __strtoul(base, 0x7fffffff, __StringRead, &source, &consumed, &negative, &overflow);
    if (endptr != 0) {
        *endptr = (char *)str + consumed;
    }
    if (overflow != 0) {
        value = 0xffffffff;
        gErrno = ERRNO_OUT_OF_RANGE;
    } else if (negative != 0) {
        value = -value;
    }
    return value;
}
