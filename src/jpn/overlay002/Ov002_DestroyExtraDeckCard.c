#include "game/ov002_areas.h"

/* Ov002_DestroyExtraDeckCard: family 3e76dd44 sibling of Ov002_DestroyDeckCard — same
 * shape, constant 0xc.
 *
 *     push  {r3, r4, r5, r6, lr}
 *     sub   sp, sp, #0x4
 *     mov   r5, r1               ; b
 *     mov   r4, r2               ; c
 *     mov   r6, r0               ; a
 *     mov   r2, r5
 *     mov   r1, #0xc
 *     bl    Ov002_GetCardWord  ; (a, 0xc, b)
 *     mov   r3, r0
 *     mov   r0, r6
 *     mov   r2, r5
 *     mov   r1, #0xc
 *     str   r4, [sp, #0x0]       ; stack arg c
 *     bl    Ov002_QueueDestroyCardOutsideField  ; (a, 0xc, b, prev, c)
 *     add   sp, sp, #0x4
 *     pop   {r3, r4, r5, r6, pc}
 */

extern int Ov002_GetCardWord(int player, int area, int index);
extern void Ov002_QueueDestroyCardOutsideField(int side, int area, int b, int card, int opposing);

void Ov002_DestroyExtraDeckCard(int a, int b, int c) {
    Ov002_QueueDestroyCardOutsideField(a, EXTRA_DECK, b, Ov002_GetCardWord(a, EXTRA_DECK, b), c);
}
