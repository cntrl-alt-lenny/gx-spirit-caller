#include "../game/ov002_effect_steps.h"
#include "../game/card_text.h"
#include "../game/ov002_summon_rules.h"

enum { ATTR_WATER = 3 };        /* inferred from the card that asks for it */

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
