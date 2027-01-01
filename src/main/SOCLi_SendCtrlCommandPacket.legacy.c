/* Sends a command to the control pipe and does not wait for its result. */

#include "game/socket_service.h"
#include <game/sockets.h>

struct CommandPipe;
struct Socket;

int SOCLi_SendCtrlCommandPacket(Socket *socket, CommandPacket *packet) {
    return SOCLi_SendCommandPacket(SOCLi_GetCtrlPipe(socket), packet);
}
