/* swprintf: writes into `data` at most `size` wide characters, the terminator included. */

#include "../game/format_text.h"

int swprintf(unsigned short *data, unsigned int size, const unsigned short *format, ...) {
    /* The arguments after format. */
    unsigned int address = ((unsigned int)&format & ~3) + sizeof(format);
    void *args = (void *)address;

    return vswprintf(data, size, format, args);
}
