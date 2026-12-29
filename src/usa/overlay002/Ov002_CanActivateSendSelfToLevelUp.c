#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_summon_rules.h"

/* The next form is searched for only when the deck is empty: any card in the deck is enough. */
int Ov002_CanActivateSendSelfToLevelUp(Ov002Effect *effect, Ov002Effect *unusedContext) {
    if (Ov002_CanSlotGoToGrave(effect->player, effect->slot) == 0) {
        return 0;
    }
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (DUEL.players[effect->player & 1].deckCount == 0 &&
            Ov002_CountListableCards(effect->player, effect->id,
                    Ov002_GetCardListArgument(effect)) == 0) {
        return 0;
    }
    return 1;
}
