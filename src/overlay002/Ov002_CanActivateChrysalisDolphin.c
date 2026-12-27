typedef unsigned short u16;

struct Obj {
    u16 f0;
    struct {
        u16 x1 : 1;
        u16 x2 : 5;
        u16 _rest : 10;
    } f2;
};

extern int data_ov002_022cf17c[];
extern int Ov002_CountFaceUpCards(int arg0);
extern int Ov002_CanTribute(int self, int player, int slot);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_GetCardListArgument(struct Obj *self);
extern int Ov002_CountListableCards(int player, int card, int filter);

int Ov002_CanActivateChrysalisDolphin(struct Obj *self) {
    int setupresult;

    if (Ov002_CountFaceUpCards(0x1a77) == 0) {
        return 0;
    }
    if (Ov002_CanTribute(self->f2.x1, self->f2.x1, self->f2.x2) == 0) {
        return 0;
    }
    if (Ov002_CanSpecialSummon(self->f2.x1) == 0) {
        return 0;
    }
    if (*(int *)((char *)data_ov002_022cf17c + (self->f2.x1 & 1) * 0x868) == 0) {
        setupresult = Ov002_GetCardListArgument(self);
        if (Ov002_CountListableCards(self->f2.x1, self->f0, setupresult) == 0) {
            return 0;
        }
    }
    return 1;
}
