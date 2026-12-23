/* func_ov002_0225923c: like func_ov002_02259204 but cmd-id is the constant 9
 * and arg0 lands in selectionFilter (+0x1d84). Same struct + store
 * schedule as the shipped sibling 02259204 (offset-member, not pointer-cast,
 * is what gives `ldr [base,#off]` instead of a pool-folded address). */
#include "../game/ov002_duel.h"

struct g73c { char _a[4]; int f4; };

extern struct g73c data_ov002_022cd65c;

void func_ov002_0225923c(int arg0) {
    data_ov002_022cf08c.selectionKind = 9;
    data_ov002_022cf08c.selectionFilter = arg0;
    data_ov002_022cf08c.actionRunning = 0;
    data_ov002_022cf08c.selectionDone = 0;
    data_ov002_022cf08c.selectionPlayer = data_ov002_022cd65c.f4;
    data_ov002_022cf08c.selectionCard = 0;
}
