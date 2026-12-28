#include "runtime/intrinsics.h"

#include "../game/server_browser.h"

/* Appends the four bytes of `value` at *cursor, and moves *cursor and *length on. */
void GsServerList_AppendWord(unsigned char **cursor, int value, int *length) {
    __memcpy(*cursor, &value, 4);
    *length += 4;
    *cursor += 4;
}
