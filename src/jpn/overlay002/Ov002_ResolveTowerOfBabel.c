struct Ov002SelfField5 {
    unsigned short f0;
    unsigned short b0     : 1;
    unsigned short field5 : 5;
    unsigned short _pad   : 10;
};

extern int Ov002_GetSlotEffectValue(int player, int slot, int effectId);
extern int Ov002_DestroySlotByCardId(int b0, int field5, int zero1, int zero2);
extern int Ov002_DealEffectDamage(struct Ov002SelfField5 *card, int side, int amount);

int Ov002_ResolveTowerOfBabel(struct Ov002SelfField5 *self) {
    int result = Ov002_GetSlotEffectValue(self->b0, self->field5, self->f0);
    Ov002_DestroySlotByCardId(self->b0, self->field5, 0, 0);
    if (result >= 0) {
        Ov002_DealEffectDamage(self, result, 0xbb8);
    }
    return 0;
}
