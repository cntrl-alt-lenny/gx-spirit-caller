/* func_ov002_021d45cc: thunk — tail-call func_ov002_021d40b0 with r0=0x1.
 *
 *     ldr ip, =
 *     mov r0, #0x1
 *     bx  ip
 */

extern void func_ov002_021d40b0(int a);

void func_ov002_021d45cc(void) {
    func_ov002_021d40b0(0x1);
}
