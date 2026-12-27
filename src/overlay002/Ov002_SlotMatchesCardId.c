/* Ov002_SlotMatchesCardId: 2-call composition preserving arg2 across
 * the first call.
 *
 *     stmdb sp!, {r4, lr}
 *     mov   r4, r2
 *     bl    Ov002_GetSlotCardId
 *     mov   r1, r4
 *     bl    Card_HasSameName
 *     ldmia sp!, {r4, pc}
 */

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Card_HasSameName(int first, int second);

int Ov002_SlotMatchesCardId(int a, int b, int c) {
    return Card_HasSameName(Ov002_GetSlotCardId(a, b), c);
}
