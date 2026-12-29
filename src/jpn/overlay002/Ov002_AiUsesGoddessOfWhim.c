#include "../game/ov002_ai.h"
#include "../game/ov002_attack.h"

int Ov002_AiUsesGoddessOfWhim(Ov002Effect *effect) {
    if (Ov002_CanStillEnterBattlePhase(effect->player) == 0) {
        return 0;
    }
    return Ov002_PassesAttackRestrictions(effect->player, effect->slot, 1) != 0;
}
