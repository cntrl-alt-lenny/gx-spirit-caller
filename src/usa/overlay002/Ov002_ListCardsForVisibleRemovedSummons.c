#include "../game/ov002_effect_steps.h"
#include "../game/card_text.h"
#include "../game/ov002_summon_rules.h"

/* Lists the player's own removed monsters that are visible and can be summoned. */
void Ov002_ListCardsForVisibleRemovedSummons(int player, int unusedEffectId, int unusedFilter) {
    u32 i;

    for (i = 0; i < DUEL.players[player & 1].removedCount; i++) {
        int id = DUEL.players[player & 1].removed[i].id;

        if (Card_IsMonster(id) != 0) {
            if (Ov002_CanSpecialSummonFromRemoved(player, player, i) != 0) {
                if (Ov002_IsCardVisible(player, REMOVED, i) != 0) {
                    Ov002_AddToCardList(player, REMOVED, i);
                }
            }
        }
    }
}
