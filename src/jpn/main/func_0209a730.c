/* func_0209a730: thunk — `PMi_AppendList(data_021a8300, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =data_021a8300
 *     bx ip
 */

extern void PMi_AppendList(void *head, int new_node);
extern char data_021a8300[];

void func_0209a730(int arg) {
    PMi_AppendList(data_021a8300, arg);
}
