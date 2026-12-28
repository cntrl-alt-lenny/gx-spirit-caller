#include "../game/ov002_effect_steps.h"

extern int Card_IsNormalMonster(int id);

void Ov002_ListCardsForNormalHandMonsters(int player, int unusedCard, int handIndex) {
    int id = DUEL.players[player & 1].hand[handIndex].id;

    if (Card_IsNormalMonster(id) == 0) {
        return;
    }
    Ov002_AddToCardList(player, HAND, handIndex);
}
