/* Ov002_CanActivateSpiritualWindArtMiyabi: sibling of Ov002_CanActivateOrderToSmash (different
 * fn-ptr). */

extern int Ov002_CountSlotsWhere(void *effect, int (*test)());
extern int Ov002_FitsSlotTributeByStats(void *effect, int player, int slot);

int Ov002_CanActivateSpiritualWindArtMiyabi(void *self) {
    return Ov002_CountSlotsWhere(self, Ov002_FitsSlotTributeByStats) > 0;
}
