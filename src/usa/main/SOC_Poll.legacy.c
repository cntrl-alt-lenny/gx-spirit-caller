#include "../game/gs_sockets.h"
#include "../game/socket_service.h"
#include "../game/thread_ops.h"

struct Socket;

#include "game/socket_address.h"

int SOC_Poll(PollFd *fds, unsigned int n, long long timeout) {
    int finite = timeout != -1;
    PollFd *p;
    unsigned int i;
    int cnt;
    int ev;
    int re;

    for (;;) {
        cnt = 0;
        p = fds;
        for (i = 0; i < n; i++, p++) {
            ev = p->events | 0xe0;
            re = SOCL_GetStatus((struct Socket *)p->socket) & ev;
            p->revents = re;
            if (re != 0) {
                cnt++;
            }
        }
        if (cnt > 0) {
            break;
        }
        if (finite && timeout <= 0) {
            break;
        }
        OS_Sleep(1);
        timeout -= 0x20b;
    }
    return cnt;
}
