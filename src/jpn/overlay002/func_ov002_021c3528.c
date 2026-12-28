#include "../game/ov002_effect_steps.h"

extern int Card_CanSpecialSummonByEffect(int id);
extern int Card_IsSpecialSummonOnly(int card);
extern int Card_IsToon(int id);
extern int Ov002_HasFaceUpToonWorld(int player);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern int Ov002_CanSpecialSummonCard(int player, int cardId);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);

/* Whether the player can Special Summon a removed card of either side. A monster that only comes
 * by Special Summon must be marked, and some of these have a condition of their own. */
int Ov002_CanSpecialSummonFromRemoved(int player, int cardPlayer, int index) {
    Ov002CardWord *removed = DUEL.players[cardPlayer & 1].removed;
    u32 id = removed[index].id;

    if (Card_CanSpecialSummonByEffect(id) == 0) {
        return 0;
    }
    if (Card_IsSpecialSummonOnly(id) != 0) {
        if (removed[index].marked == 0) {
            return 0;
        }
        if (Card_IsToon(id) != 0) {
            if (Ov002_HasFaceUpToonWorld(player) == 0) {
                return 0;
            }
        }
        switch (id) {
        case GRADIUS_OPTION:
            if (Ov002_CountFaceUpCardsOf(player, GRADIUS) == 0) {
                return 0;
            }
            break;
        case LAVA_GOLEM:
            if ((DUEL.players[player & 1].slots[PLAYER_EFFECTS].flags >> PLAYER_SUMMON_USED_BIT) &
                    1) {
                return 0;
            }
            if (Ov002_SlotHasEffect(player, PLAYER_EFFECTS, ULTIMATE_OFFERING) != 0) {
                return 0;
            }
            break;
        }
    } else {
        if (Ov002_CanSpecialSummonCard(player, id) == 0) {
            return 0;
        }
    }
    return Ov002_IsSummonTypeAndAttributeAllowed(player, id) != 0;
}
