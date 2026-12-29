#include "../game/socket_service.h"

struct Socket;
extern struct Socket *gSoclSocketList;

int SOCL_SocketIsInvalid(int socket) {
    if (socket <= 0 || SOCLi_SocketGetNextPtr(&gSoclSocketList, (struct Socket *)socket) == 0) {
        return 1;
    }
    return 0;
}
