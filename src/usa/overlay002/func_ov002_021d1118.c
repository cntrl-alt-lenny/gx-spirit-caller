/* func_ov002_021d1118: thunk — tail-call func_ov002_021d1070 with r0=0x1.
 *
 *     ldr ip, =
 *     mov r0, #0x1
 *     bx  ip
 */

extern void func_ov002_021d1070(int a);

void func_ov002_021d1118(void) {
    func_ov002_021d1070(0x1);
}
