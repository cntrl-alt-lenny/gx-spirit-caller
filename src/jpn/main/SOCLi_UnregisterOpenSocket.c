/* SOCLi_UnregisterOpenSocket: thunk — `SOCLi_SocketUnregisterList(gSoclSocketList, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =gSoclSocketList
 *     bx ip
 */

extern int SOCLi_SocketUnregisterList(void *data, int arg);
extern char gSoclSocketList[];

int SOCLi_UnregisterOpenSocket(int arg) {
    return SOCLi_SocketUnregisterList(gSoclSocketList, arg);
}
