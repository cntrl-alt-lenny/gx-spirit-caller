/* Ov002_CanActivateOrderToSmash: C-42 — fn-ptr arg + bool > 0. */

extern int Ov002_CountSlotsWhere(void *effect, int (*test)());
extern int Ov002_FitsSlotDestroyOpposingSpellTrapTarget(void *effect, int player, int slot);

int Ov002_CanActivateOrderToSmash(void *self) {
    return Ov002_CountSlotsWhere(self, Ov002_FitsSlotDestroyOpposingSpellTrapTarget) > 0;
}
