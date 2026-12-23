/* func_ov002_0225930c: guarded constant return. */
#include "../game/ov002_duel.h"

int func_ov002_0225930c(void) {
    if (data_ov002_022cf08c.selectionDone != 0 && data_ov002_022cf08c.selectedAction == 0xb) return 1;
    return 0;
}
