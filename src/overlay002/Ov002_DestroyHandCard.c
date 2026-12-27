#include "game/ov002_areas.h"

/* Ov002_DestroyHandCard: C-42 — arg-insert thunk (insert 11 as 2nd arg, shift others).
 *
 *   push {r3, lr}
 *   mov ip, r2; str r3, [sp]; mov r2, r1; mov r3, ip; mov r1, #11
 *   bl helper(self, 11, a, b, c)
 *   pop
 */

extern void Ov002_QueueDestroyCardOutsideField(void *side, int area, int a, int card, int opposing);

void Ov002_DestroyHandCard(void *self, int a, int b, int c) {
    Ov002_QueueDestroyCardOutsideField(self, HAND, a, b, c);
}
