#include "../game/format_text.h"

int sscanf(const char *src, const char *format, ...) {
    unsigned int addr = ((unsigned int)&format & ~3) + sizeof(format);
    char *args = (char *)addr;
    return vsscanf(src, format, args);
}
