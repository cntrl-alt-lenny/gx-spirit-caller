/* Require an empty spell and trap row and no face-up copy before checking the summon zone. */

struct Func0220c5a4F2 {
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};

struct Func0220c5a4Self {
    unsigned short f0;
    struct Func0220c5a4F2 f2;
};

extern int Ov002_CountSpellsAndTraps(int bit);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
struct Ov002Effect;
extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct Ov002Effect *effect, struct Ov002Effect *unusedContext);

int Ov002_CanActivateTreebornFrog(struct Func0220c5a4Self *self, struct Ov002Effect *arg1) {
    if (Ov002_CountSpellsAndTraps(self->f2.bit0) != 0)
        return 0;
    if (Ov002_CountFaceUpCardsOf(self->f2.bit0, self->f0) != 0)
        return 0;
    return Ov002_CanActivateSpecialSummonWithFreeZone((struct Ov002Effect *)self, arg1);
}
