/* Ov002_CanStillEnterBattlePhase: pool-deref + unsigned `> 3` check + helper-tail.
 *
 *     push  {r3, lr}
 *     ldr   r1, [pc, #20]
 *     ldr   r1, [r1, #0xcf8]
 *     cmp   r1, #3
 *     movhi r0, #0
 *     pophi {r3, pc}
 *     bl    helper
 *     pop   {r3, pc}
 *
 * The unsigned comparison form comes from declaring `phase` as
 * `unsigned int` (movhi is unsigned higher). With signed int, mwcc
 * would emit `movgt` (signed greater-than) — wrong predicate.
 */
#include "../game/ov002_duel.h"

extern int func_ov002_02259eb0(int x);

int Ov002_CanStillEnterBattlePhase(int x) {
    if (data_ov002_022cf08c.phase > 3) return 0;
    return func_ov002_02259eb0(x);
}
