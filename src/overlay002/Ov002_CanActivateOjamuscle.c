/* Ov002_CanActivateOjamuscle: C-42 — fn-ptr arg + bool >= 2.
 *
 *   ldr r1, [pc, #N]; bl helper(self, fn); cmp r0, #2; movge #1; movlt #0; pop
 */

extern int Ov002_CountSlotsWhere(void *effect, int (*test)());
extern int Ov002_FitsSlotFaceUpMonsterForMassDestruction(void *effect, int player, int slot);

int Ov002_CanActivateOjamuscle(void *self) {
    return Ov002_CountSlotsWhere(self, Ov002_FitsSlotFaceUpMonsterForMassDestruction) >= 2;
}
