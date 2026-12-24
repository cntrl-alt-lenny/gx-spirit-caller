/* Ov002_CanActivateTreebornFrog: 021ff3bc-query predicate — bail if Ov002_CountSpellsAndTraps(bit0)
 * or
 * Ov002_CountFaceUpCardsOf(bit0, f0) fire, else return the 021ff3bc(self, arg1) query. */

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
extern int func_ov002_021ff3bc(struct Func0220c5a4Self *self, int arg1);

int Ov002_CanActivateTreebornFrog(struct Func0220c5a4Self *self, int arg1) {
    if (Ov002_CountSpellsAndTraps(self->f2.bit0) != 0)
        return 0;
    if (Ov002_CountFaceUpCardsOf(self->f2.bit0, self->f0) != 0)
        return 0;
    return func_ov002_021ff3bc(self, arg1);
}
