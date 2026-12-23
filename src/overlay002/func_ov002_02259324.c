/* func_ov002_02259324: like func_ov002_022592ec but cmd-id is the constant 9
 * and arg0 lands in selectionFilter (+0x1d84). Same struct + store
 * schedule as the shipped sibling 022592ec (offset-member, not pointer-cast,
 * is what gives `ldr [base,#off]` instead of a pool-folded address). */
#include "game/ov002_duel.h"

struct g73c { char _a[4]; int f4; };

extern struct g73c data_ov002_022cd73c;

void func_ov002_02259324(int arg0) {
    data_ov002_022cf16c.selectionKind = 9;
    data_ov002_022cf16c.selectionFilter = arg0;
    data_ov002_022cf16c.actionRunning = 0;
    data_ov002_022cf16c.selectionDone = 0;
    data_ov002_022cf16c.selectionPlayer = data_ov002_022cd73c.f4;
    data_ov002_022cf16c.selectionCard = 0;
}
