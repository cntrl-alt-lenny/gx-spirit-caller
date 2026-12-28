/* SOCLi_SocketUnregisterTrash: thunk — `SOCLi_SocketUnregisterList(gSoclTrashSockets, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =gSoclTrashSockets
 *     bx ip
 */

struct Socket;
extern struct Socket **SOCLi_SocketUnregisterList(struct Socket **head, struct Socket *socket);
extern struct Socket *gSoclTrashSockets;

int SOCLi_SocketUnregisterTrash(int arg) {
    return (int)SOCLi_SocketUnregisterList(&gSoclTrashSockets, (struct Socket *)arg);
}
