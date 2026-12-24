/* Orig shape (68 B, 17 ARM insns):
 *
 *     push  {r4, r5, r6, lr}
 *     mov   r6, r0                    ; r6 = self (callee-saved)
 *     ldrh  r0, [r6, #2]
 *     mov   r5, r1                    ; r5 = arg1 (saved across all calls)
 *     lsl/lsr #31                      ; bit0
 *     bl    Ov002_CountSpellCountersOf       ; helper1(bit0)
 *     mov   r4, r0                    ; r4 = n (saved across helper2)
 *     mov   r0, r6                    ; helper2(self)
 *     bl    func_ov002_021f40a4
 *     cmp   r4, r0                    ; cmp n with helper2_ret
 *     movlt r0, #0
 *     poplt {r4, r5, r6, pc}          ; if n < helper2_ret: return 0
 *     mov   r0, r6                    ; r0 = self
 *     mov   r1, r5                    ; r1 = arg1
 *     bl    func_ov002_021ff310       ; helper3(self, arg1)
 *     pop   {r4, r5, r6, pc}
 */

struct Func0220673cF2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};

struct Func0220673cSelf {
    unsigned short pad0;
    struct Func0220673cF2 f2;
};

extern int Ov002_CountSpellCountersOf(unsigned int bit);
extern int func_ov002_021f40a4(struct Func0220673cSelf *self);
extern int func_ov002_021ff310(struct Func0220673cSelf *self, int arg);

int Ov002_CanActivateMiracleRestoring(struct Func0220673cSelf *self, int arg1) {
    int n = Ov002_CountSpellCountersOf(self->f2.bit0);
    if (n < func_ov002_021f40a4(self)) return 0;
    return func_ov002_021ff310(self, arg1);
}
