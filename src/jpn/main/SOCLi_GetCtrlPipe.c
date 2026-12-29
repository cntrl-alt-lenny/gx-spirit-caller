#include "../game/socket_service.h"
#include "../game/sockets.h"

CommandPipe *SOCLi_GetCtrlPipe(Socket *socket) {
    void *pipe = socket->recvPipe;

    if (pipe == 0) {
        pipe = socket->sendPipe;
    }
    return pipe;
}
