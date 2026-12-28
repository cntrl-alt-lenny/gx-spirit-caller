#include "../game/ov002_effect_steps.h"

extern int Card_CanSpecialSummonByEffect(int id);
extern int Card_AllowsFusionSummon(int a0);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);

void Ov002_ListCardsForDirectFusionSummons(int player, int unusedEffectId, int unusedFilter) {
    u32 side = player & 1;
    u32 i = 0;

    if (DUEL.players[side].extraCount > i) {
        Ov002CardWord *row;
        row = DUEL.players[side].extra;
        do {
            int id = row->id;
            if (Card_CanSpecialSummonByEffect(id) && Card_AllowsFusionSummon(id) && Ov002_IsSummonTypeAndAttributeAllowed(player, id)) {
                Ov002_AddToCardList(player, EXTRA_DECK, i);
            }
            i++;
            row++;
        } while (i < DUEL.players[side].extraCount);
    }
}
