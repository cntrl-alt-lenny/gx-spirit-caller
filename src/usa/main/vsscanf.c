#include "game/string_source.h"

extern int __StringRead(void *, int, int);
extern int __sformatter(CharSource read, void *context, const char *format,
        char *args, int secure);

int vsscanf(const char *src, const char *format, char *args) {
    StringSource in;

    in.cursor = src;
    if (src && *src) {
        in.atEnd = 0;
        return __sformatter(__StringRead, &in, format, args, 0);
    }
    return -1;
}
