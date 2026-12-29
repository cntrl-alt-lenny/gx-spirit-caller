#include "../game/ov002_ai.h"
#include "../game/ov002_counters.h"
#include "../game/ov002_slot_stats.h"

int Ov002_AiRepliesWithEternalDread(Ov002Effect *effect) {
    if (Ov002_IsCardActiveAt(effect->player, FIELD_SLOT, CLOCK_TOWER_PRISON)) {
        return Ov002_GetUncappedSlotCounterCount(effect->player, FIELD_SLOT) < 4;
    }
    return 0;
}
