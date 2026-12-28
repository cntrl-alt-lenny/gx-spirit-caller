struct Ov002SelfBitKind {
    unsigned short f_0;
    unsigned short b0 : 1;
    unsigned short _pad1 : 5;
    unsigned short kind : 6;
    unsigned short _pad2 : 4;
    unsigned short _pad4[4];
    unsigned short fieldC;
};

struct Ov002Effect;
extern int Ov002_CanActivateSummonFromDeckOrList(void *effect, void *previous);
extern int Ov002_CountFittingSlots(void *effect);
extern int Ov002_CountFreeMonsterZonesFor(const void *unusedEffect, int player);

int Ov002_CanActivateBondingH2O(struct Ov002SelfBitKind *self, struct Ov002Effect *arg1) {
    if (Ov002_CanActivateSummonFromDeckOrList(self, arg1) == 0) {
        return 0;
    }
    if (self->kind != 0x23) {
        self->fieldC = 0;
        if (Ov002_CountFittingSlots(self) < 2) {
            return 0;
        }
        self->fieldC = 2;
        if (Ov002_CountFittingSlots(self) == 0) {
            return 0;
        }
    } else {
        if (Ov002_CountFreeMonsterZonesFor(self,self->b0) == 0) {
            return 0;
        }
    }
    return 2;
}
