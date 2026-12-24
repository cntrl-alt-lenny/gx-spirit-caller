/* func_ov002_021b0c34: C-42 — multi-call thunk with conditional helper2 +
 * literal args.
 *
 * Orig shape (32 B, 8 ARM insns):
 *
 *     push  {r3, lr}
 *     bl    func_ov002_0226e46c       ; r0 = helper1()
 *     cmp   r0, #0
 *     popeq {r3, pc}                  ; if helper1==0, return
 *     mov   r0, #26
 *     mov   r1, #1
 *     bl    func_ov002_021b0c04       ; helper2(26, 1)
 *     pop   {r3, pc}
 *
 * Brief 237 C-42 (multi-call thunk shapes): identified as the dominant
 * unclassified hard-tier cluster (861 picks out of 1725 unclassified =
 * 50%). NOT a wall — ships under natural source code with no special
 * idiom. The picks were "unclassified" because no detector recognised
 * the shape; brief 237 added a C-42 detector hint to flag the family
 * for mechanical drain.
 *
 * `popeq {r3, pc}` does not set r0: the function gives nothing back, and its
 * one caller does not look at r0.
 */

extern int func_ov002_0226e46c(int);
extern void func_ov002_021b0c04(int arg0, int arg1);

/* The one caller, func_ov002_021d2a18, passes a card number that is not used here. */
void func_ov002_021b0c34(int id) {
    if (func_ov002_0226e46c(id) == 0) return;
    func_ov002_021b0c04(26, 1);
}
