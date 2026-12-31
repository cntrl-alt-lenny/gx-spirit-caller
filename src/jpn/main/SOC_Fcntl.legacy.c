#include "../game/socket_service.h"
#include "../game/sockets.h"

enum {
    FCNTL_GET_FLAGS = 3,
    FCNTL_SET_FLAGS = 4
};

#define FCNTL_NON_BLOCKING 0x4 /* the only flag there is */

int SOC_Fcntl(Socket *socket, int action, int flags) {
    if (socket == 0) {
        return -1;
    }
    switch (action) {
    case FCNTL_GET_FLAGS:
        return socket->blocking == 1 ? 0 : FCNTL_NON_BLOCKING;
    case FCNTL_SET_FLAGS:
        if (flags & FCNTL_NON_BLOCKING) {
            socket->blocking = 0;
        } else {
            socket->blocking = 1;
        }
        break;
    }
    return 0;
}
