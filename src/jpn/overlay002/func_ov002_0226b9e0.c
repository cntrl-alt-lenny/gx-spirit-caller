/* func_ov002_0226b9e0: guarded constant-return. Combined-AND form lets
 * mwcc use a single branchy first cmp + share the trailing `mov #0; bx lr`
 * with the fall-through.
 */
#include "../game/ov002_duel.h"

int func_ov002_0226b9e0(int a, int b) {
    if (a != data_ov002_022cf08c.requestPlayer && b == 0xb) return 0x800;
    return 0;
}
