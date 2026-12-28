#include "../game/ov002_effect_steps.h"

extern unsigned int Card_GetType(int id);
extern int Ov002_CanSpecialSummonFromGrave(int player, int gravePlayer, int graveIndex);

void Ov002_ListCardsForSameTypeGraveRevival(int player, int effectId, int unusedFilter) {
    unsigned int i = 0;
    Ov002CardWord *p;

    if (i < DUEL.players[player & 1].graveCount) {
        p = DUEL.players[player & 1].grave;
        do {
            if (Card_GetType(p->id) == Card_GetType(effectId)) {
                if (Ov002_CanSpecialSummonFromGrave(player, player, i) != 0) {
                    Ov002_AddToCardList(player, GRAVE, i);
                }
            }
            i++;
            p++;
        } while (i < DUEL.players[player & 1].graveCount);
    }
}
