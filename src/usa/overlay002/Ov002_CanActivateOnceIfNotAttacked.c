#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_activation.h"

int Ov002_CanActivateOnceIfNotAttacked(Ov002Effect *effect, Ov002Effect *context) {
    unsigned int flags = gOv002_Duel.players[effect->player & 1].slots[effect->slot].flags;
    if (((flags >> 22) & 1) + ((flags >> 23) & 1) != 0) {
        return 0;
    }
    return Ov002_CanActivateOncePerTurn(effect, context);
}
