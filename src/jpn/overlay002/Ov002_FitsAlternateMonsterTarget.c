#include "../game/ov002_effect.h"
#include "../game/ov002_choose_targets.h"

int Ov002_FitsAlternateMonsterTarget(Ov002Effect *effect, int b, int c) {
    if (c >= 5) {
        return 0;
    }
    return Ov002_IsAlternateEffectTarget(effect, b, c);
}
