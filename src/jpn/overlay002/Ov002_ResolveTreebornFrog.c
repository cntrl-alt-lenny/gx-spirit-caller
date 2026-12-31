#include "../game/ov002_effect.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_resolve_summon.h"

/* Recheck the spell and trap row before calling Ov002_ResolveReviveSelf. */

typedef unsigned short u16;

int Ov002_ResolveTreebornFrog(Ov002Effect *self, Ov002Effect *arg) {
    if (Ov002_CountSpellsAndTraps(self->player) != 0) {
        return 0;
    }
    return Ov002_ResolveReviveSelf(self, arg);
}
