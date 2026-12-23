/* Orig shape (32 B, 8 ARM insns):
 *
 *     push  {r3, lr}
 *     bl    func_ov002_0226e37c       ; r0 = helper1()
 *     cmp   r0, #0
 *     popeq {r3, pc}                  ; if helper1==0, return 0 (r0 still 0)
 *     mov   r0, #26
 *     mov   r1, #1
 *     bl    func_ov002_021b0b24       ; helper2(26, 1)
 *     pop   {r3, pc}
 *
 * Key detail for THIS pick: orig uses `popeq {r3, pc}` without first
 * setting r0 to 0 — because r0 IS already 0 from the helper1 return.
 * The natural source `int r = helper1(); if (r == 0) return r;` makes
 * mwcc treat r as the return value, avoiding the extra `moveq r0, #0`
 * that `return 0;` would emit.
 */

extern int func_ov002_0226e37c(void);
extern int func_ov002_021b0b24(int arg0, int arg1);

/* The one caller, func_ov002_021d2930, passes a card number that is not used here. */
int func_ov002_021b0b54(int id) {
    int r = func_ov002_0226e37c();
    if (r == 0) return r;
    return func_ov002_021b0b24(26, 1);
}
