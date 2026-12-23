/* func_0209a824: thunk — `PMi_AppendList(data_021a83e0, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =data_021a83e0
 *     bx ip
 */

extern int PMi_AppendList(void *data, int arg);
extern char data_021a83e0[];

int func_0209a824(int arg) {
    return PMi_AppendList(data_021a83e0, arg);
}
