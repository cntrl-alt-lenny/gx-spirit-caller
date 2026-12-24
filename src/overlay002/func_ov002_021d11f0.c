/* func_ov002_021d11f0: thunk — tail-call func_ov002_021d1158 with r0=0x0.
 *
 *     ldr ip, =
 *     mov r0, #0x0
 *     bx  ip
 */

extern void func_ov002_021d1158(int a);

void func_ov002_021d11f0(void) {
    func_ov002_021d1158(0x0);
}
