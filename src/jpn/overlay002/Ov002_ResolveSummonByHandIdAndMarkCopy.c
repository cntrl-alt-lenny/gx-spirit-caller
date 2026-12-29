#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_summon_rules.h"

/* Special Summons the first card of this name in the hand, and records targets[0] in an effect of
 * effect->copy, which may be another copy than the one summoned. */
int Ov002_ResolveSummonByHandIdAndMarkCopy(Ov002Effect *effect, Ov002Effect *context) {
    int handIndex = Ov002_FindInHandById(effect->player, effect->id);

    if (handIndex < 0) {
        return 0;
    }
    if (Ov002_CanActivateSpecialSummonWithFreeZone(effect, context) == 0) {
        return 0;
    }
    if (Ov002_IsSummonTypeAndAttributeAllowed(effect->player, effect->id) == 0) {
        return 0;
    }
    Ov002_QueueAddSlotEffectForCopy(effect->copy, effect->id, 1, effect->targets[0]);
    {
        int player = effect->player;
        Ov002_StartSpecialSummonAskPosition(player, &DUEL.players[player & 1].hand[handIndex], 1,
                (u32)effect->id << 16);
    }
    return 0;
}
