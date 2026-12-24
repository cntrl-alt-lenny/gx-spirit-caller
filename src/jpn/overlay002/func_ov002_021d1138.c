/* func_ov002_021d1138: thunk — tail-call func_ov002_021d1070 with r0=0x3.
 *
 *     ldr ip, =
 *     mov r0, #0x3
 *     bx  ip
 */

extern void func_ov002_021d1070(int a);

void func_ov002_021d1138(void) {
    func_ov002_021d1070(0x3);
}
