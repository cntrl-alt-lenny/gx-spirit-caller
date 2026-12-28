#include "../game/ov002_effect_steps.h"

extern u32 Card_GetLevel(int id);
extern int Card_CanSpecialSummonByEffect(int id);
extern int Card_AllowsFusionSummon(int id);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);

/* The filter is the level that the Fusion Monster must have. */
void Ov002_ListCardsForMetamorphosis(int player, int unusedCard, int filter) {
    u32 level = filter;
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].extraCount; i++) {
        int id = DUEL.players[player & 1].extra[i].id;

        if (level == Card_GetLevel(id) && Card_CanSpecialSummonByEffect(id) != 0 &&
                Card_AllowsFusionSummon(id) != 0 &&
                Ov002_IsSummonTypeAndAttributeAllowed(player, id) != 0) {
            Ov002_AddToCardList(player, EXTRA_DECK, i);
        }
    }
}
