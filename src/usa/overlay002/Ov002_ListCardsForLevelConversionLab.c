#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);

void Ov002_ListCardsForLevelConversionLab(int player, int unusedCard, int handIndex) {
    int id = DUEL.players[player & 1].hand[handIndex].id;

    if (Card_IsMonster(id) == 0) {
        return;
    }
    Ov002_AddToCardList(player, HAND, handIndex);
}
