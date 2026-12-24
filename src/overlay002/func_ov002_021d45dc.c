/* func_ov002_021d45dc: thunk — tail-call func_ov002_021d40b0 with r0=0x0.
 *
 *     ldr ip, =
 *     mov r0, #0x0
 *     bx  ip
 */

extern void func_ov002_021d40b0(int a);

void func_ov002_021d45dc(void) {
    func_ov002_021d40b0(0x0);
}
