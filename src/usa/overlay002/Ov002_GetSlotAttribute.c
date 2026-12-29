#include "../game/ov002_slot_stats.h"

int Ov002_GetSlotAttribute(int player, int slot) {
    return Ov002_GetSlotAttributeWithPriority(player, slot, 0x0);
}
