#include "../game/ov002_effect_steps.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_request.h"

/* Rolls three dice, then requests damage to the other player of 100 times their sum. */
int Ov002_ResolveFireDarts(Ov002Effect *effect, Ov002Effect *previous) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        Ov002_RequestMultipleDiceRolls(effect->player, effect->slot, 3);
        return 0x7f;
    case 0x7f: {
        int sum = DUEL.replyValues[0] + DUEL.replyValues[1] + DUEL.replyValues[2];
        Ov002_DealEffectDamage(effect, 1 - effect->player, sum * 100);
    }
    }
    return 0;
}
