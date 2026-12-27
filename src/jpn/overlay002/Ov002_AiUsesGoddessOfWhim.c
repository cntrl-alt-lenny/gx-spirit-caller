#include "../game/ov002_ai.h"

extern int Ov002_CanStillEnterBattlePhase(int player);
extern int Ov002_PassesAttackRestrictions(unsigned int bit, unsigned int fld, unsigned int mode);

int Ov002_AiUsesGoddessOfWhim(Ov002Effect *effect) {
    if (Ov002_CanStillEnterBattlePhase(effect->player) == 0) {
        return 0;
    }
    return Ov002_PassesAttackRestrictions(effect->player, effect->slot, 1) != 0;
}
