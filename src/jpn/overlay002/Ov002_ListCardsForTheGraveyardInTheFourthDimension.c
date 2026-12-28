#include "../game/ov002_effect_steps.h"

extern int Card_IsLvMonster(int id);

void Ov002_ListCardsForTheGraveyardInTheFourthDimension(int player, int unusedCard,
        int unusedArg) {
    u32 i = 0;

    if (DUEL.players[player & 1].graveCount <= i) {
        return;
    }
    do {
        if (Card_IsLvMonster(DUEL.players[player & 1].grave[i].id) != 0) {
            Ov002_AddToCardList(player, GRAVE, i);
        }
        i++;
    } while (i < DUEL.players[player & 1].graveCount);
}
