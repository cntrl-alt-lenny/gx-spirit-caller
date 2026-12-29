#include "../game/ov002_effect.h"
#include "../game/ov002_resolve_moves.h"

int Ov002_ResolveSkullDescoveryKnight(Ov002Effect *effect, Ov002Effect *previous) {
    while (effect->value-- != 0) {
        previous--;
    }
    return Ov002_ResolveNegateAndDestroyAcrossAreas(effect, previous);
}
