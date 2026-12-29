#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_summon_rules.h"

int Ov002_CanActivateWithHandAndSummonPermission(Ov002Effect *effect, Ov002Effect *unusedContext) {
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    return (int)gOv002_Duel.players[effect->player & 1].handCount != 0;
}
