/* func_ov002_0228dd84: family cc6d27cc — forward Ov002_GetSlotCardId's
 * result to Ov002_CountListableCards(self, 0x157a, result).
 *
 *     push  {r4, lr}
 *     mov   r4, r0
 *     bl    Ov002_GetSlotCardId
 *     mov   r2, r0
 *     ldr   r1, .L_0228dda4      ; .word 0x157a
 *     mov   r0, r4
 *     bl    Ov002_CountListableCards  ; (self, 0x157a, Ov002_GetSlotCardId(self))
 *     pop   {r4, pc}
 */

extern int Ov002_GetSlotCardId(void *self, int);
extern int Ov002_CountListableCards(void *self, int b, int c);

int func_ov002_0228dd84(void *self, int arg1) {
    return Ov002_CountListableCards(self, 0x157a, Ov002_GetSlotCardId(self, arg1));
}
