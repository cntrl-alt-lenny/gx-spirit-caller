/* Ov002_GetSlotBaseAttack: twin of `_021c8470` — different callee
 * (`Ov002_ComputeBaseCardStats`), reads baseAttack. sp3.
 */
#include "game/ov002_core.h"

extern void Ov002_ComputeBaseCardStats(int side, int slot, Ov002CardStats *out);

int Ov002_GetSlotBaseAttack(int a, int b) {
    Ov002CardStats stats;
    Ov002_ComputeBaseCardStats(a, b, &stats);
    return stats.baseAttack;
}
