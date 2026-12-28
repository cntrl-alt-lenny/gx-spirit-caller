#include "../game/sockets.h"

Socket **SOCLi_SocketGetNextPtr(Socket **self, Socket *target) {
    Socket *cur = *self;
    Socket **link = self;

    if (cur == 0) {
        goto notfound;
    }
    while (1) {
        if (cur == target) {
            return link;
        }
        link = &cur->next;
        cur = cur->next;
        if (cur == 0) {
            goto notfound;
        }
    }

notfound:
    return 0;
}
