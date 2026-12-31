#include "../game/socket_service.h"
#include "../game/sockets.h"

struct CommandPipe;
struct Socket;

int SOCLi_ExecCommandPacketInCtrlPipe(Socket *socket, CommandPacket *packet) {
    return SOCLi_ExecCommandPacket(SOCLi_GetCtrlPipe(socket), packet);
}
