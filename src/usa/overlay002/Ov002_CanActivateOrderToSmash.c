extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
extern int func_ov002_021ebd98(void *self, int player, int idx);

int Ov002_CanActivateOrderToSmash(void *self) {
    return Ov002_CountSlotsWhere(self, func_ov002_021ebd98) > 0;
}
