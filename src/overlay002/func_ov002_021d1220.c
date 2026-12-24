/* func_ov002_021d1220: thunk — tail-call func_ov002_021d1158 with r0=0x3.
 *
 *     ldr ip, =
 *     mov r0, #0x3
 *     bx  ip
 */

extern void func_ov002_021d1158(int a);

void func_ov002_021d1220(void) {
    func_ov002_021d1158(0x3);
}
