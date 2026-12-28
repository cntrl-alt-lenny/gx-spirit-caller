#include "../game/ov002_ai.h"

extern int Ov002_IsCardActiveAt(int player, int slot, int cardId);
extern int Ov002_GetUncappedSlotCounterCount(int player, int slot);

int Ov002_AiRepliesWithEternalDread(Ov002Effect *effect) {
    if (Ov002_IsCardActiveAt(effect->player, FIELD_SLOT, CLOCK_TOWER_PRISON)) {
        return Ov002_GetUncappedSlotCounterCount(effect->player, FIELD_SLOT) < 4;
    }
    return 0;
}
