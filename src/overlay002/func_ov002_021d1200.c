/* func_ov002_021d1200: thunk — tail-call func_ov002_021d1158 with r0=0x1.
 *
 *     ldr ip, =
 *     mov r0, #0x1
 *     bx  ip
 */

extern void func_ov002_021d1158(int a);

void func_ov002_021d1200(void) {
    func_ov002_021d1158(0x1);
}
