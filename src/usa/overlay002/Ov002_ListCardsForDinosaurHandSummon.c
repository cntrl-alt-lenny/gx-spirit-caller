#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern unsigned int Card_GetType(int id);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);

void Ov002_ListCardsForDinosaurHandSummon(int player, int unusedEffectId, int filter) {
    int id = ((Ov002CardWord *)(((char *)&DUEL) + (player & 1) * (int)sizeof(Ov002Player) + filter *
            4 +
            288))->id;
    if (Card_IsMonster(id) == 0) {
        return;
    }
    if (Card_GetType(id) != 9) {
        return;
    }
    if (Ov002_CanSpecialSummonCard(player, id) == 0) {
        return;
    }
    Ov002_AddToCardList(player, HAND, filter);
}
