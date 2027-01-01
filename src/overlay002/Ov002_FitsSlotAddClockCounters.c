#include "game/ov002_battle.h"
#include "game/card_ids.h"
#include "game/ov002_effect.h"

/* A face-up Clock Tower Prison in the Field Spell slot, with slot flag 6 clear. */
int Ov002_FitsSlotAddClockCounters(Ov002Effect *unusedEffect, int player, int slot) {
    if (slot != FIELD_SLOT) {
        return 0;
    }
    if (SLOT(player, slot).faceUp == 0) {
        return 0;
    }
    if ((SLOT(player, slot).flags >> SLOT_EFFECTS_DISABLED_BIT) & 1) {
        return 0;
    }
    return SLOT(player, slot).card.id == CLOCK_TOWER_PRISON;
}
