#include "../game/ov002_slot_stats.h"

int Ov002_SlotHasAttribute(int player, int slot, int bit) {
    int v = Ov002_GetSlotAttributeMask(player, slot);
    return (v & (1 << bit)) > 0;
}
