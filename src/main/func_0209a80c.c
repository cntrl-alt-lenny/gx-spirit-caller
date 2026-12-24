/* func_0209a80c: thunk — `PMi_DeleteList(data_021a83d8, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =data_021a83d8
 *     bx ip
 */

extern void PMi_DeleteList(void *data, int arg);
extern char data_021a83d8[];

void func_0209a80c(int arg) {
    PMi_DeleteList(data_021a83d8, arg);
}
