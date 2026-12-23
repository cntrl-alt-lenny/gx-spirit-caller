/* func_ov004_021d3978: frameless-leaf struct init (default tier). */
#include "../game/ov004_core.h"

void func_ov004_021d3978(Ov004State *p, int a1, int a2) {
    p->waitState = a1;
    p->waitTime = a2;
    p->state = 35;
    p->entered = 1;
    p->step = 0;
}
