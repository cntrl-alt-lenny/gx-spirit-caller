#include "../game/ov002_chain.h"
#include "../game/ov002_summon_rules.h"

/* The player may Special Summon and tribute this monster. */
int Ov002_CanActivateHandOfNephthys(Ov002Effect *effect) {
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    return Ov002_CanTribute(effect->player, effect->player, effect->slot) != 0;
}
