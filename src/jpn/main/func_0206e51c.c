/* func_0206e51c: thunk — `func_0206e50c(data_0219ec68, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =data_0219ec68
 *     bx ip
 */

extern void func_0206e50c(void *head, int new_node);
extern char data_0219ec68[];

void func_0206e51c(int arg) {
    func_0206e50c(data_0219ec68, arg);
}
