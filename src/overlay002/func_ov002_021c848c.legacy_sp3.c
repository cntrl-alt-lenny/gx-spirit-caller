/* func_ov002_021c848c: twin of `_021c8470` — different callee
 * (`func_ov002_021c46a8`), reads baseAttack. sp3.
 */
#include "game/ov002_core.h"

extern void func_ov002_021c46a8(int a, int b, Ov002CardStats *out);

int func_ov002_021c848c(int a, int b) {
    Ov002CardStats stats;
    func_ov002_021c46a8(a, b, &stats);
    return stats.baseAttack;
}
