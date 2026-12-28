#include "../game/ov002_effect_steps.h"

extern int Card_IsMonster(int id);
extern int Ov002_CanSpecialSummonFromRemoved(int player, int cardPlayer, int index);
extern int Ov002_IsCardVisible(int player, int area, int index);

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
