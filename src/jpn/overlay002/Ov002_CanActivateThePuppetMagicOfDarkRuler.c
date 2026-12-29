#include "../game/ov002_effect.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_summon_rules.h"

int Ov002_CanActivateThePuppetMagicOfDarkRuler(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    return Ov002_CanActivateWithListableCard(effect, previous) != 0 ? 2 : 0;
}
