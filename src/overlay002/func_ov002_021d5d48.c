/* func_ov002_021d5d48: thunk — tail-call func_ov002_021d5d58 with r3=0xa.
 *
 *     ldr ip, =
 *     mov r3, #0xa
 *     bx  ip
 */

extern void func_ov002_021d5d58(int a, int b, int c, int d);

void func_ov002_021d5d48(int a, int b, int c, int _unused) {
    func_ov002_021d5d58(a, b, c, 0xa);
}
