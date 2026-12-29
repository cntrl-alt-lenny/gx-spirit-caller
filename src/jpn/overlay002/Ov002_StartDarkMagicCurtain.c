#include "../game/ov002_effect.h"
#include "../game/ov002_start_effect.h"

int Ov002_StartDarkMagicCurtain(Ov002Effect *effect, Ov002Effect *previous) {
    Ov002_StartAddPlayerEffectForCopy(effect);
    return Ov002_StartPayLifePoints(effect, previous);
}
