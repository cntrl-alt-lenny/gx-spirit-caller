/* func_ov002_0228de34: family cc6d27cc sibling of 0228dd84 — same
 * shape, literal 0x198e.
 *
 *     push  {r4, lr}
 *     mov   r4, r0
 *     bl    Ov002_GetSlotCardId
 *     mov   r2, r0
 *     ldr   r1, .L_0228de54      ; .word 0x198e
 *     mov   r0, r4
 *     bl    Ov002_CountListableCards  ; (self, 0x198e, Ov002_GetSlotCardId(self))
 *     pop   {r4, pc}
 */

extern int Ov002_GetSlotCardId(void *self, int);
extern int Ov002_CountListableCards(void *self, int b, int c);

void func_ov002_0228de34(void *self, int arg1) {
    Ov002_CountListableCards(self, 0x198e, Ov002_GetSlotCardId(self, arg1));
}
