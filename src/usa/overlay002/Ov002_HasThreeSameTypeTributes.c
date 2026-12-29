#include "game/ov002_effect_cards.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_summon_materials.h"
#include "../game/ov002_summon_rules.h"

extern unsigned int Card_GetType(int id);

int Ov002_HasThreeSameTypeTributes(int player, int card) {
    int i;
    int count = 0;
    int doubleTributes = 0;
    int hasReusableZone = 0;
    Ov002Slot *slot;
    if (Ov002_CountActiveCards(MASK_OF_RESTRICT) > 0) {
        return 0;
    }
    slot = DUEL.players[player & 1].slots;
    for (i = 0; i < MONSTER_SLOTS; i++, slot++) {
        if (slot->card.id != 0 && Ov002_CanTributeForSummon(player, player, i) != 0) {
            int type = Ov002_GetSlotType(player, i);
            if (type == Card_GetType(card)) {
                count++;
                if (Ov002_CountsAsTwoTributes(player, card, player, i) != 0) {
                    doubleTributes++;
                }
                if (Ov002_IsZoneUsable(player, i) != 0) {
                    hasReusableZone = 1;
                }
            }
        }
    }
    /* Original bug: zero is a valid free slot. Failure returns -1. */
    if (hasReusableZone == 0 && Ov002_FindFreeMonsterZone(player) == 0) {
        return 0;
    }
    return count + doubleTributes >= 3;
}
