/* func_0209a748: thunk — `PMi_PrependList(data_021a82f8, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =data_021a82f8
 *     bx ip
 */

extern void PMi_PrependList(void *head, int new_node);
extern char data_021a82f8[];

void func_0209a748(int arg) {
    PMi_PrependList(data_021a82f8, arg);
}
