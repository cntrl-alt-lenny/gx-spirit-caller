/* func_ov002_021d1128: thunk — tail-call func_ov002_021d1070 with r0=0x2.
 *
 *     ldr ip, =
 *     mov r0, #0x2
 *     bx  ip
 */

extern void func_ov002_021d1070(int a);

void func_ov002_021d1128(void) {
    func_ov002_021d1070(0x2);
}
