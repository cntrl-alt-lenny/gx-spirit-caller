/* SOCLi_UnregisterOpenSocket: thunk — `SOCLi_SocketUnregisterList(gSoclSocketList, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =gSoclSocketList
 *     bx ip
 */

#include "../game/socket_lists.h"
#include "../game/socket_service.h"

struct Socket;

int SOCLi_UnregisterOpenSocket(int arg) {
    return (int)SOCLi_SocketUnregisterList(&gSoclSocketList, (struct Socket *)arg);
}
