/* func_ov002_021ab864: thunk — tail-call func_ov002_021aa558 with r1=0x0.
 *
 *     ldr ip, =
 *     mov r1, #0x0
 *     bx  ip
 */

extern void func_ov002_021aa558(int a, int b);

void func_ov002_021ab864(int a) {
    func_ov002_021aa558(a, 0x0);
}
