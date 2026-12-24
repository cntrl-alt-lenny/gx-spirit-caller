/* func_ov002_021d1148: thunk — tail-call func_ov002_021d1070 with r0=0x4.
 *
 *     ldr ip, =
 *     mov r0, #0x4
 *     bx  ip
 */

extern void func_ov002_021d1070(int a);

void func_ov002_021d1148(void) {
    func_ov002_021d1070(0x4);
}
