#include "runtime/intrinsics.h"
#include "../game/server_browser.h"

void GsServerList_ReadAddress(GsServerList *list, unsigned char *data, int len, void *address,
        unsigned short *port) {
    unsigned char flags;

    if (len < 5) {
        return;
    }
    flags = *data++;
    __memcpy(address, data, 4);
    data += 4;
    len -= 5;
    if (flags & GS_ENTRY_PORT) {
        if (len < 2) {
            return;
        }
        __memcpy(port, data, 2);
    } else {
        *port = list->defaultPort;
    }
}
