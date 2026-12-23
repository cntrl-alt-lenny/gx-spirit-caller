/* func_ov002_021c84c4: twin of `_021c848c` — same callee, reads
 * baseDefense. sp3.
 */
#include "game/ov002_core.h"

extern void func_ov002_021c46a8(int a, int b, Ov002CardStats *out);

int func_ov002_021c84c4(int a, int b) {
    Ov002CardStats stats;
    func_ov002_021c46a8(a, b, &stats);
    return stats.baseDefense;
}
