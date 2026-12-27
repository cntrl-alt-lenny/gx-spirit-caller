/* Ov002_GetSlotBaseDefense: twin of `_021c83ac` — same callee, reads
 * baseDefense. sp3.
 */
#include "game/ov002_core.h"

extern void Ov002_ComputeBaseCardStats(int side, int slot, Ov002CardStats *out);

int Ov002_GetSlotBaseDefense(int a, int b) {
    Ov002CardStats stats;
    Ov002_ComputeBaseCardStats(a, b, &stats);
    return stats.baseDefense;
}
