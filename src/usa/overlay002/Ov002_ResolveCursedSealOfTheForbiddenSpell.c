#include "../game/ov002_chain.h"

extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int Ov002_ResolveNegateAndDestroyEffect(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_ResolveCursedSealOfTheForbiddenSpell(Ov002Effect *effect, Ov002Effect *previous) {
    switch (EFFECTS.resolveResult) {
    case 0x80:
        Ov002_AddPlayerEffect(1 - effect->player, effect->id, 5, previous->id);
        return 0x7f;
    case 0x7f:
        Ov002_ResolveNegateAndDestroyEffect(effect, previous);
        break;
    }
    return 0;
}
