#include "game/ov002_extra_cards.h"
#include "../game/ov002_counters.h"
#include "../game/ov002_slot_effects.h"

int Ov002_CountMagicReflectorCounters(int player, int slot) {
    return Ov002_CountSlotEffects(player, slot, MAGIC_REFLECTOR);
}
