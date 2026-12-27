#include "../game/ov002_effect_steps.h"

extern unsigned int Card_GetType(int id);
extern int func_ov002_021c3304(int player, int gravePlayer, int graveIndex);

void Ov002_ListCardsForSameTypeGraveRevival(int player, int effectId, int unusedFilter) {
    unsigned int i = 0;
    Ov002CardWord *p;

    if (i < DUEL.players[player & 1].graveCount) {
        p = DUEL.players[player & 1].grave;
        do {
            if (Card_GetType(p->id) == Card_GetType(effectId)) {
                if (func_ov002_021c3304(player, player, i) != 0) {
                    Ov002_AddToCardList(player, GRAVE, i);
                }
            }
            i++;
            p++;
        } while (i < DUEL.players[player & 1].graveCount);
    }
}
