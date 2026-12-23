/* func_0209a83c: thunk — `PMi_PrependList(data_021a83d8, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =data_021a83d8
 *     bx ip
 */

extern int PMi_PrependList(void *data, int arg);
extern char data_021a83d8[];

int func_0209a83c(int arg) {
    return PMi_PrependList(data_021a83d8, arg);
}
