#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_summon_rules.h"

int Ov002_CanActivateSummonFromDeckOrList(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    return Ov002_CanActivateWithDeckOrListEntry(effect, previous);
}
