/* func_0206e4ec: thunk — `SOCLi_SocketUnregisterList(data_0219ed4c, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =data_0219ed4c
 *     bx ip
 */

extern int SOCLi_SocketUnregisterList(void *data, int arg);
extern char data_0219ed4c[];

int func_0206e4ec(int arg) {
    return SOCLi_SocketUnregisterList(data_0219ed4c, arg);
}
