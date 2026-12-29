#include "../game/ov002_counters.h"
#include "../game/ov002_slot_effects.h"

int Ov002_CountCounters1A90(int player, int slot) {
    return Ov002_CountSlotEffects(player, slot, 0x1a90);
}
