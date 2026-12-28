/* Ov002_CanActivateFinalDestiny: C-39 — 5-arg call. helper(bit0@2, 5, b6_14@4,
 * 0, 0) where the last arg is passed on the stack. Return result != 0.
 *
 *     push  {r3, lr}
 *     mov   r3, #0x0 ; str r3, [sp, #0x0]       ; stack arg = 0
 *     ldrh  r2, [r0, #0x2] ; ldrh r0, [r0, #0x4] ; mov r1, #0x5
 *     lsl   ip, r2, #0x1f ; lsl r2, r0, #0x11
 *     lsr   r0, ip, #0x1f      ; bit0@2
 *     lsr   r2, r2, #0x17      ; bits 6-14 of @4
 *     bl    Ov002_HasDiscardCostCards
 *     cmp   r0, #0x0 ; movne r0, #0x1 ; moveq r0, #0x0
 *     pop   {r3, pc}
 */

typedef unsigned short u16;

struct S02201810 {
    u16 _0;
    u16 bit0 : 1;
    u16 f2rest : 15;
    u16 f4lo6 : 6;
    u16 b6_14 : 9;
    u16 f4b15 : 1;
};

extern int Ov002_HasDiscardCostCards(int player, int count, int excludedCopy, int monstersOnly,
        int spellsOnly);

int Ov002_CanActivateFinalDestiny(struct S02201810 *self) {
    return Ov002_HasDiscardCostCards(self->bit0, 5, self->b6_14, 0, 0) != 0;
}
