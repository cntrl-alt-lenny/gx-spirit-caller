#include "game/ov002_effect_cards.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_stats.h"

/* Interior label at the first slot's counter. */
extern char gOv002_Duel_SlotCounter[];

int Ov002_FilterAncientGearCastle(int player, int area, int index) {
    int slot = area + index;

    if (SUMMON.player != player) {
        return 0;
    }
    if (slot < FIRST_BACK_ROW) {
        return 0;
    }
    if (slot >= FIELD_SLOT) {
        return 0;
    }
    if (Ov002_CountActiveCards(MASK_OF_RESTRICT) != 0) {
        return 0;
    }
    if (Ov002_IsCardActiveAt(player, slot, ANCIENT_GEAR_CASTLE) == 0) {
        goto ret0;
    }
    {
        int level = Ov002_GetHandCardLevel(SUMMON.player, SUMMON.copy);
        int required = (level >= 7 ? 1 : 0) + 1;
        int counters = (int)gOv002_Duel.players[SUMMON.player & 1].slots[slot].counter;
        if ((u32)counters >= (u32)required) {
            return PICK_TARGET_MASK;
        }
    }
ret0:
    return 0;
}
