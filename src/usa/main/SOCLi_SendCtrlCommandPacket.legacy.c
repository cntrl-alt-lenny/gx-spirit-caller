/* SOCLi_SendCtrlCommandPacket: twin of SOCLi_ExecCommandPacketInCtrlPipe — different second
 * callee. Style A → .legacy.c.
 */

#include <game/sockets.h>

extern void *SOCLi_GetCtrlPipe(void *a);

int SOCLi_SendCtrlCommandPacket(Socket *socket, CommandPacket *packet) {
    return SOCLi_SendCommandPacket(SOCLi_GetCtrlPipe(socket), packet);
}
