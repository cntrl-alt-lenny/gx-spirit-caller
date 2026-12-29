#include "../game/ov002_chain.h"
#include "../game/ov002_resolve_moves.h"
#include "../game/ov002_slot_effects.h"

int Ov002_ResolveCursedSealOfTheForbiddenSpell(Ov002Effect *effect, Ov002Effect *previous) {
    switch (EFFECTS.resolveResult) {
    case 0x80:
        Ov002_QueueAddPlayerEffect(1 - effect->player, effect->id, 5, previous->id);
        return 0x7f;
    case 0x7f:
        Ov002_ResolveNegateAndDestroyEffect(effect, previous);
        break;
    }
    return 0;
}
