/* SOCLi_ExecCommandPacketInCtrlPipe: 2-call composition preserving arg1 across the
 * first call. Style A epilogue (`pop {r4, lr}; bx lr`) → .legacy.c.
 *
 *     stmdb sp!, {r4, lr}
 *     mov   r4, r1
 *     bl    SOCLi_GetCtrlPipe
 *     mov   r1, r4
 *     bl    SOCLi_ExecCommandPacket
 *     ldmia sp!, {r4, lr}
 *     bx    lr
 */

#include <game/sockets.h>

struct CommandPipe;
struct Socket;
extern struct CommandPipe *SOCLi_GetCtrlPipe(struct Socket *socket);

int SOCLi_ExecCommandPacketInCtrlPipe(Socket *socket, CommandPacket *packet) {
    return SOCLi_ExecCommandPacket(SOCLi_GetCtrlPipe(socket), packet);
}
