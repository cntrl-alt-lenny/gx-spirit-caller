/* Ov002_FitsSlotArmedDragonLV5: require func_ov002_021c1e10, then delegate to
 * Ov002_FitsSlotDestroyOpposingUpToAttack (all three args forwarded). */
extern int func_ov002_021c1e10(void *card, int side, int slot);
extern int Ov002_FitsSlotDestroyOpposingUpToAttack(void *self, int player, int idx);
int Ov002_FitsSlotArmedDragonLV5(void *self, int player, int idx) {
    if (func_ov002_021c1e10(self, player, idx) == 0)
        return 0;
    return Ov002_FitsSlotDestroyOpposingUpToAttack(self, player, idx);
}
