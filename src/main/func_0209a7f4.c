/* func_0209a7f4: thunk — `PMi_DeleteList(data_021a83e0, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =data_021a83e0
 *     bx ip
 */

extern int PMi_DeleteList(void *data, int arg);
extern char data_021a83e0[];

int func_0209a7f4(int arg) {
    return PMi_DeleteList(data_021a83e0, arg);
}
