#include "../game/ov002_effect_steps.h"
#include "../game/card_data.h"
#include "../game/card_text.h"
#include "../game/ov002_summon_rules.h"

extern unsigned int Card_GetLevel(int id);

/* Lists the monsters in the Deck of Level 2 or lower with card frame 0 that can be Special
 * Summoned. */
void Ov002_ListCardsForHumanWaveTactics(int player, int unusedEffectId, int unusedFilter) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].deckCount; i++) {
        int id = DUEL.players[player & 1].deck[i].id;

        if (Card_IsMonster(id) != 0 && (int)Card_GetLevel(id) <= 2 && Card_GetFrame(id) == 0) {
            if (Ov002_CanSpecialSummonCard(player, id) != 0) {
                Ov002_AddToCardList(player, DECK, i);
            }
        }
    }
}
