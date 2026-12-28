#include "../game/ov002_effect.h"

extern int Ov002_ResolveNegateAndDestroyAcrossAreas(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_ResolveSkullDescoveryKnight(Ov002Effect *effect, Ov002Effect *previous) {
    while (effect->value-- != 0) {
        previous--;
    }
    return Ov002_ResolveNegateAndDestroyAcrossAreas(effect, previous);
}
