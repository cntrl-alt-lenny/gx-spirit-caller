#include "../game/socket_service.h"

struct Socket;

int Gs_SetSocketBlocking(struct Socket *self, int flag) {
    int cur = SOC_Fcntl(self, 3, 0);
    int newval = flag ? (cur & ~4) : (cur | 4);
    return SOC_Fcntl(self, 4, newval) == 0;
}
