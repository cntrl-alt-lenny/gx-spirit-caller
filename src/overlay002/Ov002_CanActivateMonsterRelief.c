#include "game/ov002_chain.h"
#include "game/ov002_activation.h"
#include "game/ov002_activation_summon.h"

int Ov002_CanActivateMonsterRelief(Ov002Effect *effect, Ov002Effect *context) {
    if (Ov002_CanActivateOnOpposingAttack(effect, context) == 0) {
        return 0;
    }
    return Ov002_CanActivateSummonFromHandList(effect, context) != 0;
}
