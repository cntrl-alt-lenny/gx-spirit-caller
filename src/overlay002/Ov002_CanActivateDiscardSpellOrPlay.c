typedef unsigned short u16;

struct Self0 {
    u16 f0;
    u16 bit0 : 1;
    u16 _rest0 : 11;
    u16 f2_1213 : 2;
    u16 _rest1 : 2;
    u16 f4lo6 : 6;
    u16 b6_14 : 9;
    u16 f4b15 : 1;
};

extern int Ov002_HasDiscardCostCards(int player, int count, int excludedCopy, int monstersOnly,
        int spellsOnly);

struct Ov002Effect;
int Ov002_CanActivateDiscardSpellOrPlay(struct Self0 *self, struct Ov002Effect *unused1) {
    if (Ov002_HasDiscardCostCards(self->bit0, 1, self->b6_14, 0, 1) != 0) return 2;
    return self->f2_1213 == 0;
}
