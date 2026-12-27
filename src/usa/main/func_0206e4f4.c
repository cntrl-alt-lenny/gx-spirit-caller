/* func_0206e4f4: thunk — `func_0206e50c(data_0219ec6c, arg)`.
 *
 *     ldr ip, =
 *     mov r1, r0
 *     ldr r0, =data_0219ec6c
 *     bx ip
 */

extern void func_0206e50c(void *head, int new_node);
extern char data_0219ec6c[];

void func_0206e4f4(int arg) {
    func_0206e50c(data_0219ec6c, arg);
}
