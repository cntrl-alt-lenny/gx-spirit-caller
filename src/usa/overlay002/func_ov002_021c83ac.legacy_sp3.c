/* func_ov002_021c83ac: twin of `_021c8390` — different callee
 * (`func_ov002_021c45c8`), reads baseAttack. sp3.
 */
#include "game/ov002_core.h"

extern void func_ov002_021c45c8(int a, int b, Ov002CardStats *out);

int func_ov002_021c83ac(int a, int b) {
    Ov002CardStats stats;
    func_ov002_021c45c8(a, b, &stats);
    return stats.baseAttack;
}
