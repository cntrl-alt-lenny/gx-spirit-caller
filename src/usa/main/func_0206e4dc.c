/* func_0206e4dc: thunk — `SOCLi_SocketUnregisterList(data_0219ec68, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =data_0219ec68
 *     bx ip
 */

extern int SOCLi_SocketUnregisterList(void *data, int arg);
extern char data_0219ec68[];

int func_0206e4dc(int arg) {
    return SOCLi_SocketUnregisterList(data_0219ec68, arg);
}
