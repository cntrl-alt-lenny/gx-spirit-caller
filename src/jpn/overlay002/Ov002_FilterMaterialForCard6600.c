#include "../game/ov002_battle.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_summon_materials.h"

int Ov002_FilterMaterialForCard6600(int player, int area, int index) {
    Ov002Slot *entry;
    int slot = area + index;

    if (player != (int)SUMMON.player) {
        return 0;
    }
    if (slot > FIELD_SLOT) {
        return 0;
    }

    entry = &SLOT(player, slot);
    if (entry->card.id == 0) {
        return 0;
    }

    if (slot < FIRST_BACK_ROW) {
        if (Ov002_IsTrapMonster(player, slot) == 0) {
            goto fail;
        }
    }

    if (Ov002_CanSlotGoToGrave(player, slot) != 0) {
        return PICK_TARGET_MASK;
    }

fail:
    return 0;
}
