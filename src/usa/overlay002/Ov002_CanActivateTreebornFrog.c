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
extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct Func0220c5a4Self *effect, int arg1);

int Ov002_CanActivateTreebornFrog(struct Func0220c5a4Self *self, int arg1) {
    if (Ov002_CountSpellsAndTraps(self->f2.bit0) != 0)
        return 0;
    if (Ov002_CountFaceUpCardsOf(self->f2.bit0, self->f0) != 0)
        return 0;
    return Ov002_CanActivateSpecialSummonWithFreeZone(self, arg1);
}
