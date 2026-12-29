/* SOCLi_AddSocketToTrash: thunk — `SOCLi_AddSocketToList(gSoclTrashSockets, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =gSoclTrashSockets
 *     bx ip
 */

#include "../game/socket_service.h"

struct Socket;
extern struct Socket *gSoclTrashSockets;

void SOCLi_AddSocketToTrash(struct Socket *socket) {
    SOCLi_AddSocketToList(&gSoclTrashSockets, socket);
}
