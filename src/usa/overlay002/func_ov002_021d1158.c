/* func_ov002_021d1158: thunk — tail-call func_ov002_021d1070 with r0=0x5.
 *
 *     ldr ip, =
 *     mov r0, #0x5
 *     bx  ip
 */

extern void func_ov002_021d1070(int a);

void func_ov002_021d1158(void) {
    func_ov002_021d1070(0x5);
}
