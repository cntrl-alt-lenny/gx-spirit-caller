#include "../game/ov002_effect_steps.h"
#include "game/ov002_extra_cards.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_summon_rules.h"

/* Needs Neo Space, a tributable source card and a player who may Special Summon. With an empty Deck
 * there must also be a listable card. */
int Ov002_CanActivateChrysalisDolphin(Ov002Effect *effect) {
    int filter;

    if (Ov002_CountFaceUpCards(NEO_SPACE) == 0) {
        return 0;
    }
    if (Ov002_CanTribute(effect->player, effect->player, effect->slot) == 0) {
        return 0;
    }
    if (Ov002_CanSpecialSummon(effect->player) == 0) {
        return 0;
    }
    if (gOv002_Duel.players[effect->player & 1].deckCount == 0) {
        filter = Ov002_GetCardListArgument(effect);
        if (Ov002_CountListableCards(effect->player, effect->id, filter) == 0) {
            return 0;
        }
    }
    return 1;
}
