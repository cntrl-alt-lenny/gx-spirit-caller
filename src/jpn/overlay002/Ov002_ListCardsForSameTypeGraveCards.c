#include "../game/ov002_effect_steps.h"

extern unsigned int Card_GetType(int id);

void Ov002_ListCardsForSameTypeGraveCards(int player, int effectId, int unusedFilter) {
    unsigned idx = 0;

    if (DUEL.players[player & 1].graveCount > idx) {
        Ov002CardWord *row = DUEL.players[player & 1].grave;
        Ov002Player *base = &DUEL.players[player & 1];
        do {
            if (Card_GetType(row->id) == Card_GetType(effectId)) {
                Ov002_AddToCardList(player, GRAVE, idx);
            }
            idx++;
            row++;
        } while (idx < base->graveCount);
    }
}
