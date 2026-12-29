#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_summon_rules.h"

void Ov002_ListCardsForLevelFourHandSummon(int player, int unusedEffectId, int filter) {
    Ov002CardWord *card = &DUEL.players[player & 1].hand[filter];
    int id = card->id;

    if (Ov002_GetHandCardLevel(player, COPY_AT(card)) != 4) {
        return;
    }
    if (Ov002_CanSpecialSummonCard(player, id) == 0) {
        return;
    }
    Ov002_AddToCardList(player, HAND, filter);
}
