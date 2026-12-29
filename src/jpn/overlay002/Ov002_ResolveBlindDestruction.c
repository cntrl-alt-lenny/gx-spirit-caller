#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_request.h"

/* targets[0] holds the die roll. */
int Ov002_ResolveBlindDestruction(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case 0x80:
        Ov002_RequestDieRoll(effect->player, effect->slot);
        return 0x7f;
    case 0x7f:
        effect->targets[0] = DUEL.replyValues[0];
        Ov002_DestroySlots(effect, Ov002_GetFittingSlots(effect));
        return 0;
    default:
        return 0;
    }
}
