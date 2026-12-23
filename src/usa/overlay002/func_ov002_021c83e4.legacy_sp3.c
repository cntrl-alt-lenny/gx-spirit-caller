/* func_ov002_021c83e4: twin of `_021c83ac` — same callee, reads
 * baseDefense. sp3.
 */
#include "game/ov002_core.h"

extern void func_ov002_021c45c8(int a, int b, Ov002CardStats *out);

int func_ov002_021c83e4(int a, int b) {
    Ov002CardStats stats;
    func_ov002_021c45c8(a, b, &stats);
    return stats.baseDefense;
}
