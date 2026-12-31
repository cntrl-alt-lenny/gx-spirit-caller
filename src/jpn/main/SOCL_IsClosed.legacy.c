#include "../game/socket_service.h"
#include "../game/sockets.h"

/* 1 when a number from 0 on is in neither list of sockets. For a number that was a socket this
 * means that it is closed and its memory freed. */
int SOCL_IsClosed(int socket) {
    if (socket >= 0 && SOCL_SocketIsInvalid(socket) != 0 && SOCL_SocketIsInTrash(socket) == 0) {
        return 1;
    }
    return 0;
}
