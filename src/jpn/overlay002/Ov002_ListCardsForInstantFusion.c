#include "../game/ov002_effect_choices.h"

extern u32 Card_GetLevel(int id);
extern int Card_AllowsFusionSubstitute(int x);
extern int Card_AllowsFusionSummon(int a0);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);

/* List the Fusion Monsters up to Level 5 that can be summoned. Those that allow no substitute
 * for a material are left out. */
void Ov002_ListCardsForInstantFusion(int player, int unusedCard, int unusedFilter) {
    int side = player & 1;
    u32 extraIndex;
    Ov002CardWord *card;

    extraIndex = 0;
    if (DUEL.players[side].extraCount <= extraIndex) {
        return;
    }
    card = DUEL.players[side].extra;
    do {
        int id = card->id;

        if ((int)Card_GetLevel(id) <= 5 && Card_AllowsFusionSubstitute(id) != 0 &&
                Ov002_IsSummonTypeAndAttributeAllowed(player, id) != 0 &&
                Card_AllowsFusionSummon(id) != 0) {
            Ov002_AddToCardList(player, EXTRA_DECK, extraIndex);
        }
        extraIndex++;
        card++;
    } while (extraIndex < DUEL.players[side].extraCount);
}
