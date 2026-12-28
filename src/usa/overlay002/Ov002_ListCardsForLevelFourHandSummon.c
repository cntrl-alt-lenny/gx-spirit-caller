#include "../game/ov002_effect_steps.h"

extern int Ov002_GetHandCardLevel(int side, int copy);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);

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
