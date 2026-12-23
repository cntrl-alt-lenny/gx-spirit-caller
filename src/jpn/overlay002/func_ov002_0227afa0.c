/* func_ov002_0227afa0: pattern N4 — 2-helper if-else reg-alloc.
 *
 *     push  {r3, lr}
 *     ldr   r3, [pc, #24]
 *     ldr   r3, [r3]
 *     cmp   r3, r0
 *     bne   .L_else
 *     bl    helper1
 *     pop   {r3, pc}
 *   .L_else:
 *     bl    helper2
 *     pop   {r3, pc}
 */
extern int data_ov002_022cd444;
extern void func_ov002_0227adf0(int arg, int a, int b);
extern void func_ov002_0227ae40(int arg, int a, int b);

void func_ov002_0227afa0(int arg, int a, int b) {
    if (data_ov002_022cd444 == arg) {
        func_ov002_0227adf0(arg, a, b);
    } else {
        func_ov002_0227ae40(arg, a, b);
    }
}
