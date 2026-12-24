/* Ov002_DestroyDeckCard: family 3e76dd44 — call Ov002_GetCardWord(a,
 * 0xd, b), then Ov002_QueueDestroyCardOutsideField(a, 0xd, b, that_result, c) with c
 * passed on the stack (5th arg).
 *
 *     push  {r3, r4, r5, r6, lr}
 *     sub   sp, sp, #0x4
 *     mov   r5, r1               ; b
 *     mov   r4, r2               ; c
 *     mov   r6, r0               ; a
 *     mov   r2, r5
 *     mov   r1, #0xd
 *     bl    Ov002_GetCardWord  ; (a, 0xd, b)
 *     mov   r3, r0
 *     mov   r0, r6
 *     mov   r2, r5
 *     mov   r1, #0xd
 *     str   r4, [sp, #0x0]       ; stack arg c
 *     bl    Ov002_QueueDestroyCardOutsideField  ; (a, 0xd, b, prev, c)
 *     add   sp, sp, #0x4
 *     pop   {r3, r4, r5, r6, pc}
 */

extern int Ov002_GetCardWord(int a, int k, int b);
extern void Ov002_QueueDestroyCardOutsideField(int a, int k, int b, int r, int c);

void Ov002_DestroyDeckCard(int a, int b, int c) {
    Ov002_QueueDestroyCardOutsideField(a, 0xd, b, Ov002_GetCardWord(a, 0xd, b), c);
}
