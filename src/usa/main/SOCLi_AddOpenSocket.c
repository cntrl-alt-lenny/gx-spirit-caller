/* SOCLi_AddOpenSocket: thunk — `SOCLi_AddSocketToList(gSoclSocketList, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =gSoclSocketList
 *     bx ip
 */

#include "../game/socket_service.h"

struct Socket;
extern struct Socket *gSoclSocketList;

void SOCLi_AddOpenSocket(struct Socket *socket) {
    SOCLi_AddSocketToList(&gSoclSocketList, socket);
}
