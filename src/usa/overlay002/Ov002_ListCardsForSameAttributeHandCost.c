#include "../game/ov002_effect_steps.h"
#include "../game/card_data.h"
#include "../game/card_text.h"
#include "../game/ov002_leave_field.h"

void Ov002_ListCardsForSameAttributeHandCost(int player, int sourceCardId, int handIndex) {
    int id = DUEL.players[player & 1].hand[handIndex].id;

    if (Card_IsMonster(id) == 0) {
        return;
    }
    if (Ov002_CardHasAttribute(id, Card_GetAttribute(sourceCardId)) == 0) {
        return;
    }
    if (Ov002_GoesToGrave(COPY(DUEL.players[player & 1].hand[handIndex])) == 0) {
        return;
    }
    Ov002_AddToCardList(player, HAND, handIndex);
}
