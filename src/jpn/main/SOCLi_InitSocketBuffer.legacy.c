#include "../game/sockets.h"

/* Returns the next four-byte aligned buffer address. */

char *SOCLi_InitSocketBuffer(char *buffer, SocketBuffer *descriptor, int size) {
    descriptor->data = size ? buffer : 0;
    descriptor->size = size;
    return buffer + SOCLi_RoundUp4(size);
}
