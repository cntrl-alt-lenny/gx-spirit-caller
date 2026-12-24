extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
extern int func_ov002_021ea2a0(void *self, int player, int idx);

int Ov002_CanActivateSpiritualWindArtMiyabi(void *self) {
    return Ov002_CountSlotsWhere(self, func_ov002_021ea2a0) > 0;
}
