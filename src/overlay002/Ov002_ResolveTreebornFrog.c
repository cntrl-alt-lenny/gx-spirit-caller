/* Recheck the spell and trap row before calling Ov002_ResolveReviveSelf. */

typedef unsigned short u16;

struct S02235d40 {
    u16 f0;
    u16 bit0 : 1;
    u16 rest : 15;
};

extern int Ov002_CountSpellsAndTraps(int bit);
extern int Ov002_ResolveReviveSelf(struct S02235d40 *effect, int arg);

int Ov002_ResolveTreebornFrog(struct S02235d40 *self, int arg) {
    if (Ov002_CountSpellsAndTraps(self->bit0) != 0) return 0;
    return Ov002_ResolveReviveSelf(self, arg);
}
