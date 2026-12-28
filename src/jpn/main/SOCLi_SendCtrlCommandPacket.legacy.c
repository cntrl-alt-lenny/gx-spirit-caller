/* SOCLi_SendCtrlCommandPacket: twin of SOCLi_ExecCommandPacketInCtrlPipe — different second
 * callee. Style A → .legacy.c.
 */

#include <game/sockets.h>

struct CommandPipe;
struct Socket;
extern struct CommandPipe *SOCLi_GetCtrlPipe(struct Socket *socket);

int SOCLi_SendCtrlCommandPacket(Socket *socket, CommandPacket *packet) {
    return SOCLi_SendCommandPacket(SOCLi_GetCtrlPipe(socket), packet);
}
