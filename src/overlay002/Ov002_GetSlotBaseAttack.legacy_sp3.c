#include "game/ov002_core.h"

extern void Ov002_ComputeBaseCardStats(int side, int slot, Ov002CardStats *out);

int Ov002_GetSlotBaseAttack(int player, int slot) {
    Ov002CardStats stats;
    Ov002_ComputeBaseCardStats(player, slot, &stats);
    return stats.baseAttack;
}
