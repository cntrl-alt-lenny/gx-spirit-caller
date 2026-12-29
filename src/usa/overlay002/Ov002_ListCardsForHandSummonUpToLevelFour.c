#include "../game/ov002_effect_steps.h"
#include "../game/card_text.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_summon_rules.h"

void Ov002_ListCardsForHandSummonUpToLevelFour(int player, int unusedEffectId, int filter) {
    int id = DUEL.players[player & 1].hand[filter].id;

    if (Card_IsMonster(id) == 0) {
        return;
    }
    if (Ov002_GetHandCardLevel(player, DUEL.players[player & 1].hand[filter].index * 2 +
            DUEL.players[player & 1].hand[filter].player) > 4) {
        return;
    }
    if (Ov002_CanSpecialSummonCard(player, id) == 0) {
        return;
    }
    Ov002_AddToCardList(player, HAND, filter);
}
