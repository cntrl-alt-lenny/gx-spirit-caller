#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_queue.h"

int Ov002_ResolveRepeatLifeChangePerGraveCopy(Ov002Effect *effect) {
    int i;

    if (effect->effectNegated) {
        return 0;
    }
    switch (effect->id) {
    case NUMINOUS_HEALER:
        Ov002_QueueGainLifePoints(effect->player, 1000);
        for (i = 0; i < Ov002_CountInGraveByExactId(effect->player, effect->id); i++) {
            Ov002_QueueGainLifePoints(effect->player, 500);
        }
        break;
    case ATTACK_AND_RECEIVE:
        Ov002_DealEffectDamage(effect, 1 - effect->player, 700);
        for (i = 0; i < Ov002_CountInGraveByExactId(effect->player, effect->id); i++) {
            Ov002_DealEffectDamage(effect, 1 - effect->player, 300);
        }
        break;
    }
    return 0;
}
