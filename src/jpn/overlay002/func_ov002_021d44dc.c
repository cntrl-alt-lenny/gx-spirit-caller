/* func_ov002_021d44dc: thunk — tail-call func_ov002_021d3fc0 with r0=0x1.
 *
 *     ldr ip, =
 *     mov r0, #0x1
 *     bx  ip
 */

extern void func_ov002_021d3fc0(int a);

void func_ov002_021d44dc(void) {
    func_ov002_021d3fc0(0x1);
}
