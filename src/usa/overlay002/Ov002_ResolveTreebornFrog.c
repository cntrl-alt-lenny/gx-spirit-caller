#include "../game/ov002_effect.h"

/* Recheck the spell and trap row before calling Ov002_ResolveReviveSelf. */

typedef unsigned short u16;

extern int Ov002_CountSpellsAndTraps(int bit);
extern int Ov002_ResolveReviveSelf(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_ResolveTreebornFrog(Ov002Effect *self, Ov002Effect *arg) {
    if (Ov002_CountSpellsAndTraps(self->player) != 0) return 0;
    return Ov002_ResolveReviveSelf(self, arg);
}
