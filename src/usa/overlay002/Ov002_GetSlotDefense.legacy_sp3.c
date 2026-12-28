/* Ov002_GetSlotDefense: twin of `_021c8390` — same callee, reads
 * buf[+0x18]. sp3.
 */

#include "game/ov002_core.h"

extern void Ov002_ComputeCardStats(int player, int slot, Ov002CardStats *ctx);

int Ov002_GetSlotDefense(int a, int b) {
    Ov002CardStats stats;
    Ov002_ComputeCardStats(a, b, &stats);
    return stats.defense;
}
