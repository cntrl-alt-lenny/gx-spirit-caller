/* Orig shape (32 B, 8 ARM insns):
 *
 *     push  {r3, lr}
 *     bl    func_ov002_0226e37c       ; r0 = helper1()
 *     cmp   r0, #0
 *     popeq {r3, pc}                  ; if helper1==0, return
 *     mov   r0, #26
 *     mov   r1, #1
 *     bl    func_ov002_021b0b24       ; helper2(26, 1)
 *     pop   {r3, pc}
 *
 * `popeq {r3, pc}` does not set r0: the function gives nothing back, and its
 * one caller does not look at r0.
 */

extern int func_ov002_0226e37c(int);
extern void func_ov002_021b0b24(int arg0, int arg1);

/* The one caller, func_ov002_021d2930, passes a card number that is not used here. */
void func_ov002_021b0b54(int id) {
    if (func_ov002_0226e37c(id) == 0) return;
    func_ov002_021b0b24(26, 1);
}
