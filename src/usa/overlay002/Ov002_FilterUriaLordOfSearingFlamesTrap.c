#include "../game/ov002_battle.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_summon_materials.h"

extern unsigned int Card_GetType(int id);

int Ov002_FilterUriaLordOfSearingFlamesTrap(int player, int area, int index) {
    int slot = area + index;
    int id;
    if (player != SUMMON.player) {
        return 0;
    }
    if (slot > FIELD_SLOT) {
        return 0;
    }
    id = SLOT(player, slot).card.id;
    if (id == 0) {
        return 0;
    }
    if (SLOT(player, slot).faceUp == 0) {
        return 0;
    }
    if (Card_GetType(id) != CARD_TYPE_TRAP) {
        return 0;
    }
    if (slot >= FIRST_BACK_ROW || Ov002_IsTrapMonster(player, slot) != 0) {
        if (Ov002_CanSlotGoToGrave(player, slot) != 0) {
            return PICK_TARGET_MASK;
        }
    }
    return 0;
}
