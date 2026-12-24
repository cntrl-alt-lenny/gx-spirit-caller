struct Card {
    unsigned short id;
    unsigned short side : 1;
    unsigned short slot : 5;
    unsigned short rest : 10;
};
extern int Ov002_CountSlotMatches(int self, int arg2);
extern unsigned int Card_GetIcon(int id);
extern unsigned int Card_GetType(int id);
extern int func_ov002_02281920(int a, int b);

int func_ov002_02291160(struct Card *self, int unused1) {
    if (Ov002_CountSlotMatches(self->side, self->id) - (self->slot <= 10) <= 0)
        return 1;
    if (Card_GetIcon(self->id) == 4) {
        if (Card_GetType(self->id) == 23) {
            if (func_ov002_02281920(self->side, 0x19a3)) return 1;
        } else {
            if (func_ov002_02281920(self->side, 0x19a4)) return 1;
        }
    }
    return 0;
}
