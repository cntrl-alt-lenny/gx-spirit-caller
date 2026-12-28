/* SOCLi_UnregisterOpenSocket: thunk — `SOCLi_SocketUnregisterList(gSoclSocketList, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =gSoclSocketList
 *     bx ip
 */

struct Socket;
extern struct Socket **SOCLi_SocketUnregisterList(struct Socket **head, struct Socket *socket);
extern struct Socket *gSoclSocketList;

int SOCLi_UnregisterOpenSocket(int arg) {
    return (int)SOCLi_SocketUnregisterList(&gSoclSocketList, (struct Socket *)arg);
}
