/* func_0209a824: thunk — `PMi_AppendList(data_021a83e0, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =data_021a83e0
 *     bx ip
 */

extern void PMi_AppendList(void *head, int new_node);
extern char data_021a83e0[];

void func_0209a824(int arg) {
    PMi_AppendList(data_021a83e0, arg);
}
