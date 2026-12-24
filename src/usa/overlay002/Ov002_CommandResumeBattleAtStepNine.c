/* Ov002_CommandResumeBattleAtStepNine: enter request state 9 — reset the duel-command block and
 * the queue tail. */
#include "../game/ov002_duel.h"

struct g950 { char _a[2060]; int f2060; };

extern struct g950 data_ov002_022ce870;
extern void func_ov002_021ab784(int a);
void Ov002_CommandResumeBattleAtStepNine(void) {
    func_ov002_021ab784(0);
    data_ov002_022cf08c.battleStep = 9;
    data_ov002_022cf08c.battleStepState = 0;
    data_ov002_022ce870.f2060 = 0;
}
