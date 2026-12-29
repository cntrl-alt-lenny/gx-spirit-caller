#include "../game/format_text.h"
#include "../game/string_source.h"

int vsscanf(const char *src, const char *format, char *args) {
    StringSource in;

    in.cursor = src;
    if (src && *src) {
        in.atEnd = 0;
        return __sformatter(__StringRead, &in, format, args, 0);
    }
    return -1;
}
