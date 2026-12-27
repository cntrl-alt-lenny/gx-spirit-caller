/* Ov002_ResolveBottomlessTrapHole: C-42 — 0-arg helper + 3-arg helper(self, ret, 2) + return 0.
 *
 *   push {r4, lr}; mov r4, r0
 *   bl Ov002_GetFittingSlots()
 *   mov r1, r0; mov r0, r4; mov r2, #2
 *   bl Ov002_RemoveSlotsFromPlay(self, ret, 2)
 *   mov r0, #0; pop
 */

extern int Ov002_GetFittingSlots(void *effect);
extern int Ov002_RemoveSlotsFromPlay(void *self, int n, int k);

int Ov002_ResolveBottomlessTrapHole(void *self) {
    int n = Ov002_GetFittingSlots(self);
    Ov002_RemoveSlotsFromPlay(self, n, 2);
    return 0;
}
