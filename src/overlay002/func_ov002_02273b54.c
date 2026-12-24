/* func_ov002_02273b54: C-39g global-ptr-chase (gotcha 15).
 * Takes no args -> the global loads into r0 and is reused (orig).
 * A stray live arg would push the global to r1 (the 69% miss).
 */
#include "game/ov002_selection.h"

extern void Ov002_QueueLoseLifePointsAsCost(int a, int b);
extern int func_ov002_02271ab4(void);
int func_ov002_02273b54(void) {
    if (data_ov002_022cd300.flag1) {
        Ov002_QueueLoseLifePointsAsCost(data_ov002_022cd300.player, 500);
        return 1;
    }
    return func_ov002_02271ab4();
}
