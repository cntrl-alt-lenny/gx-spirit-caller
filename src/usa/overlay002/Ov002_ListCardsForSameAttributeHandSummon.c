#include "../game/ov002_effect_steps.h"

extern unsigned int Card_GetAttribute(int id);
extern int Ov002_CardHasAttribute(int a, int b);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);

void Ov002_ListCardsForSameAttributeHandSummon(int targetPlayer, int effectId, int filter) {
    int player = targetPlayer & 1;
    Ov002CardWord *row = DUEL.players[player].hand;
    unsigned int cardId = row[filter].id;
    int normalized;

    normalized = Card_GetAttribute(effectId);
    if (Ov002_CardHasAttribute(cardId, normalized) == 0) {
        return;
    }
    if (Ov002_CanSpecialSummonCard(targetPlayer, cardId) == 0) {
        return;
    }
    Ov002_AddToCardList(targetPlayer, HAND, filter);
}
