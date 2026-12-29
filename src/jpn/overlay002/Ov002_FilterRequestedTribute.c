#include "../game/ov002_request_values.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_slot_stats.h"
#include "../game/ov002_summon_materials.h"
#include "../game/ov002_summon_rules.h"

int Ov002_FilterRequestedTribute(int player, int area, int index) {
    int slot = area + index;
    int requiredType;
    if (slot <= LAST_MONSTER_SLOT && Ov002_CanTribute(TURN.requestPlayer, player, slot) != 0) {
        if (REQUEST.values[0] != (u16)((u8)player | ((u8)slot << 8))) {
            requiredType = ((int)REQUEST.values[1] >> 8) & 0xff;
            if (requiredType != 0 && requiredType != Ov002_GetSlotType(player, slot)) {
                return 0;
            }
            return (gOv002_RequestReplyValues[player + 1] & (1 << slot)) ? 0 : PICK_TARGET_MASK;
        }
    }
    return 0;
}
