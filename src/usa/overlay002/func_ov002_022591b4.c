/* func_ov002_022591b4: returns `selectionActive ? selectionKind : 0` (test-and-load
 * variant on the same struct rather than null-deref through a pointer).
 */
#include "../game/ov002_duel.h"

int func_ov002_022591b4(int unused0) {
    return data_ov002_022cf08c.selectionActive ? data_ov002_022cf08c.selectionKind : 0;
}
