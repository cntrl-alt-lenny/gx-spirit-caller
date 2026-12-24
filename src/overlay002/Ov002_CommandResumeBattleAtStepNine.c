/* Ov002_CommandResumeBattleAtStepNine: enter request state 9 — reset the duel-command block and
 * the queue tail. */
#include "game/ov002_duel.h"

struct g950 { char _a[2060]; int f2060; };

extern struct g950 data_ov002_022ce950;
extern void func_ov002_021ab864(int a);
void Ov002_CommandResumeBattleAtStepNine(void) {
    func_ov002_021ab864(0);
    data_ov002_022cf16c.battleStep = 9;
    data_ov002_022cf16c.battleStepState = 0;
    data_ov002_022ce950.f2060 = 0;
}
