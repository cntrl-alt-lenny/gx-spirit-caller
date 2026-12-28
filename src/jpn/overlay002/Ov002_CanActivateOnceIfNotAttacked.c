#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

extern int Ov002_CanActivateOncePerTurn(Ov002Effect *effect, Ov002Effect *unusedContext);

int Ov002_CanActivateOnceIfNotAttacked(Ov002Effect *effect, Ov002Effect *context) {
    unsigned int flags = *(unsigned int *)(gOv002_Duel_SlotFlags + (effect->player & 1) *
            (int)sizeof(Ov002Player) +
            effect->slot * (int)sizeof(Ov002Slot));
    if (((flags >> 22) & 1) + ((flags >> 23) & 1) != 0) {
        return 0;
    }
    return Ov002_CanActivateOncePerTurn(effect, context);
}
