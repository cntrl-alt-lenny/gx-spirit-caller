/* func_ov002_021e1314: thunk — tail-call func_ov002_021e0f6c with r3=0x1.
 *
 *     ldr ip, =
 *     mov r3, #0x1
 *     bx  ip
 */

extern void func_ov002_021e0f6c(int a, int b, int c, int d);

void func_ov002_021e1314(int a, int b, int c) {
    func_ov002_021e0f6c(a, b, c, 0x1);
}
