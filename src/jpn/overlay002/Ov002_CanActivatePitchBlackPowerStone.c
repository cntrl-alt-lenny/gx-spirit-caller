struct Func021ff320F2 {
    unsigned short bit0 : 1;
    unsigned short field5 : 5;
    unsigned short pad6 : 6;
    unsigned short field12 : 2;
    unsigned short rest : 2;
};
struct Func021ff320Self {
    unsigned short pad0;
    struct Func021ff320F2 f2;
};
extern char data_ov002_022d008c[];
extern int Ov002_CanActivateOncePerTurn(struct Func021ff320Self *effect, int unused1);
extern int Ov002_CountFittingSlots(void *effect);

int Ov002_CanActivatePitchBlackPowerStone(struct Func021ff320Self *self, int arg1) {
    if (*(int *)(data_ov002_022d008c + 0xcec) == self->f2.bit0) {
        if (Ov002_CanActivateOncePerTurn(self, arg1) != 0) {
            if (Ov002_CountFittingSlots(self) != 0) return 2;
        }
    }
    if (self->f2.field12 == 0) return 3;
    return 0;
}
