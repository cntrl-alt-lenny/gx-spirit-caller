/* The character reader over a string, for __strtoul, __strtold and __sformatter. */
#include "../game/string_source.h"

int __StringRead(void *context, int ch, int action) {
    StringSource *source = (StringSource *)context;

    switch (action) {
    case READ_GET: {
        char next = *source->cursor;

        if (next == 0) {
            source->atEnd = 1;
            return -1;
        }
        source->cursor++;
        return (unsigned char)next;
    }
    case READ_UNGET:
        /* Ungetting the end only clears the flag. */
        if (source->atEnd == 0) {
            source->cursor--;
        } else {
            source->atEnd = 0;
        }
        return ch;
    case READ_AT_END:
        return source->atEnd;
    default:
        return 0;
    }
}
