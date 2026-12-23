/* func_ov002_021b141c: if the actionRunning latch is set, run func_ov002_021b12bc and
 * (when selectionDone is clear) drop the latch; report whether it was set. */
#include "game/ov002_duel.h"

extern void func_ov002_021b12bc(void);
int func_ov002_021b141c(void) {
    if (data_ov002_022cf16c.actionRunning == 0)
        return 0;
    func_ov002_021b12bc();
    if (data_ov002_022cf16c.selectionDone == 0)
        data_ov002_022cf16c.actionRunning = 0;
    return 1;
}
