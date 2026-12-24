/* func_ov002_021d1240: thunk — tail-call func_ov002_021d1158 with r0=0x5.
 *
 *     ldr ip, =
 *     mov r0, #0x5
 *     bx  ip
 */

extern void func_ov002_021d1158(int a);

void func_ov002_021d1240(void) {
    func_ov002_021d1158(0x5);
}
