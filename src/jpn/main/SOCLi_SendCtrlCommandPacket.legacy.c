/* SOCLi_SendCtrlCommandPacket: twin of SOCLi_ExecCommandPacketInCtrlPipe — different second
 * callee. Style A → .legacy.c.
 */

#include "../game/socket_service.h"
#include "../game/sockets.h"

struct CommandPipe;
struct Socket;

int SOCLi_SendCtrlCommandPacket(Socket *socket, CommandPacket *packet) {
    return SOCLi_SendCommandPacket(SOCLi_GetCtrlPipe(socket), packet);
}
