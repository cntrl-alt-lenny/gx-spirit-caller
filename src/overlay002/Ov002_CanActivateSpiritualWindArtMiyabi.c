/* Ov002_CanActivateSpiritualWindArtMiyabi: sibling of Ov002_CanActivateOrderToSmash (different
 * fn-ptr). */

extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
extern int func_ov002_021ea390(void *self, int player, int idx);

int Ov002_CanActivateSpiritualWindArtMiyabi(void *self) {
    return Ov002_CountSlotsWhere(self, func_ov002_021ea390) > 0;
}
