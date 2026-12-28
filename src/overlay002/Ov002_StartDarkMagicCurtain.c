/* Ov002_StartDarkMagicCurtain: C-42 — 2-helper sequence with same args.
 *
 *   push {r3, r4, r5, lr}
 *   mov r5, r0; mov r4, r1
 *   bl helper1(self, arg1)
 *   mov r0, r5; mov r1, r4
 *   bl helper2(self, arg1)
 *   pop
 */

#include "game/ov002_effect.h"

extern int Ov002_StartAddPlayerEffectForCopy(Ov002Effect *effect);
extern int Ov002_StartPayLifePoints(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_StartDarkMagicCurtain(Ov002Effect *effect, Ov002Effect *previous) {
    Ov002_StartAddPlayerEffectForCopy(effect);
    return Ov002_StartPayLifePoints(effect, previous);
}
