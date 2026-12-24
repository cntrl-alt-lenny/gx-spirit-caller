/* func_0209a700: thunk — `PMi_DeleteList(data_021a8300, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =data_021a8300
 *     bx ip
 */

extern void PMi_DeleteList(void *data, int arg);
extern char data_021a8300[];

void func_0209a700(int arg) {
    PMi_DeleteList(data_021a8300, arg);
}
