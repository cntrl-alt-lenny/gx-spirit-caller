#include "../game/ov002_battle.h"
#include "../game/ov002_fusion_rules.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_summon_rules.h"

extern unsigned int Card_GetType(int id);

/* Lists the Fusion monsters of type 7 that can be made from the hand and field. */
void Ov002_ListCardsForPowerBond(int player, int unusedEffectId, int unusedFilter) {
    unsigned int count =
        gOv002_Duel.players[player & 1].extraCount;
    unsigned int i = 0;
    if (i < count) {
        Ov002CardWord *extra = (Ov002CardWord *)((char *)&DUEL + PLAYER_OFFSET(player) + 0x3a0);
        do {
            int id = extra[i].id;
            if (Card_GetType(id) == 7) {
                if (Ov002_IsSummonTypeAndAttributeAllowed(player, id) != 0) {
                    if (Ov002_CanFuseFromHandOrField(player, id) != 0) {
                        Ov002_AddToCardList(player, EXTRA_DECK, i);
                    }
                }
            }
            i++;
        } while (i < DUEL.players[player & 1].extraCount);
    }
}
