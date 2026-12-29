#include "../game/ov002_effect_steps.h"
#include "../game/ov002_summon_rules.h"

extern unsigned int Card_GetType(int id);

void Ov002_ListCardsForSameTypeHandSummon(int player, int effectId, int filter) {
    int id = ((Ov002CardWord *)(((char *)&DUEL) + (player & 1) * (int)sizeof(Ov002Player) + filter *
            4 +
            288))->id;
    if (Card_GetType(id) != Card_GetType(effectId)) {
        return;
    }
    if (Ov002_CanSpecialSummonCard(player, id) == 0) {
        return;
    }
    Ov002_AddToCardList(player, HAND, filter);
}
