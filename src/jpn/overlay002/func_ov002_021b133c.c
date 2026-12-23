/* func_ov002_021b133c: if the actionRunning latch is set, run func_ov002_021b11dc and
 * (when selectionDone is clear) drop the latch; report whether it was set. */
#include "../game/ov002_duel.h"

extern void func_ov002_021b11dc(void);
int func_ov002_021b133c(void) {
    if (data_ov002_022cf08c.actionRunning == 0)
        return 0;
    func_ov002_021b11dc();
    if (data_ov002_022cf08c.selectionDone == 0)
        data_ov002_022cf08c.actionRunning = 0;
    return 1;
}
