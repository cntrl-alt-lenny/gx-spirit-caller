/* SOCLi_SocketUnregisterTrash: thunk — `SOCLi_SocketUnregisterList(gSoclTrashSockets, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =gSoclTrashSockets
 *     bx ip
 */

extern int SOCLi_SocketUnregisterList(void *data, int arg);
extern char gSoclTrashSockets[];

int SOCLi_SocketUnregisterTrash(int arg) {
    return SOCLi_SocketUnregisterList(gSoclTrashSockets, arg);
}
