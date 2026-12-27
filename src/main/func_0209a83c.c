/* func_0209a83c: thunk — `PMi_PrependList(data_021a83d8, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =data_021a83d8
 *     bx ip
 */

extern void PMi_PrependList(void *head, int new_node);
extern char data_021a83d8[];

void func_0209a83c(int arg) {
    PMi_PrependList(data_021a83d8, arg);
}
