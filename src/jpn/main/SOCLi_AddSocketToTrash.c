/* SOCLi_AddSocketToTrash: thunk — `SOCLi_AddSocketToList(gSoclTrashSockets, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =gSoclTrashSockets
 *     bx ip
 */

struct Socket;
extern void SOCLi_AddSocketToList(struct Socket **head, struct Socket *new_node);
extern struct Socket *gSoclTrashSockets;

void SOCLi_AddSocketToTrash(struct Socket *socket) {
    SOCLi_AddSocketToList(&gSoclTrashSockets, socket);
}
