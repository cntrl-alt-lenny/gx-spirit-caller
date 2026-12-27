/* func_0206e568: thunk — `func_0206e580(data_0219ed4c, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =data_0219ed4c
 *     bx ip
 */

extern void func_0206e580(void *head, int new_node);
extern char data_0219ed4c[];

void func_0206e568(int arg) {
    func_0206e580(data_0219ed4c, arg);
}
