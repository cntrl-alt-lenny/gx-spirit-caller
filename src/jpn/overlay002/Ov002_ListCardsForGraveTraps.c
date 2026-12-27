#include "../game/ov002_effect_steps.h"

extern u32 Card_GetType(int id);

void Ov002_ListCardsForGraveTraps(int player, int unusedEffectId, int unusedFilter) {
    u32 i = 0;

    if (DUEL.players[player & 1].graveCount <= i) {
        return;
    }
    do {
        if (Card_GetType(DUEL.players[player & 1].grave[i].id) == CARD_TYPE_TRAP) {
            Ov002_AddToCardList(player, GRAVE, i);
        }
        i++;
    } while (i < DUEL.players[player & 1].graveCount);
}
