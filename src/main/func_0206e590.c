/* func_0206e590: thunk — `func_0206e580(data_0219ed48, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =data_0219ed48
 *     bx ip
 */

extern void func_0206e580(void *head, int new_node);
extern char data_0219ed48[];

void func_0206e590(int arg) {
    func_0206e580(data_0219ed48, arg);
}
