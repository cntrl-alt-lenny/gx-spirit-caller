#include "../game/socket_service.h"
#include "../game/socket_callbacks.h"

void *AllocFunc_SOCL(unsigned int size) {
    int totalSize = size + sizeof(int);
    int *header = gSocAlloc(0, totalSize);

    if (header != 0) {
        *header++ = totalSize;
    }
    return header;
}
