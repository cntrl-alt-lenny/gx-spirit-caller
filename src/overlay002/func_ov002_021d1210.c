/* func_ov002_021d1210: thunk — tail-call func_ov002_021d1158 with r0=0x2.
 *
 *     ldr ip, =
 *     mov r0, #0x2
 *     bx  ip
 */

extern void func_ov002_021d1158(int a);

void func_ov002_021d1210(void) {
    func_ov002_021d1158(0x2);
}
