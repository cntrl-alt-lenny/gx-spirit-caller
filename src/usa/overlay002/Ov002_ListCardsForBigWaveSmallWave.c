#include "../game/ov002_effect_steps.h"

enum { ATTR_WATER = 3 };        /* inferred from the card that asks for it */

extern int Card_IsMonster(int id);
extern int Ov002_CardHasAttribute(int cardId, int attribute);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);

/* Lists the WATER monsters in the player's hand that can be Special Summoned. */
void Ov002_ListCardsForBigWaveSmallWave(int player, int unusedEffectId, int unusedFilter) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].handCount; i++) {
        u32 id = DUEL.players[player & 1].hand[i].id;

        if (Card_IsMonster(id) != 0 && Ov002_CardHasAttribute(id, ATTR_WATER) != 0 &&
                Ov002_CanSpecialSummonCard(player, id) != 0) {
            Ov002_AddToCardList(player, HAND, i);
        }
    }
}
