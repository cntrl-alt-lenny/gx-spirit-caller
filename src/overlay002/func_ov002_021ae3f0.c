/* func_ov002_021ae3f0: thunk — tail-call func_ov002_021aba60 with r1=0x0.
 *
 *     ldr ip, =
 *     mov r1, #0x0
 *     bx  ip
 */

extern void func_ov002_021aba60(int a, int b);

void func_ov002_021ae3f0(int a) {
    func_ov002_021aba60(a, 0x0);
}
