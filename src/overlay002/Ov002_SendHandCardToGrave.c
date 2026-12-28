#include "game/ov002_duel.h"
#include "game/ov002_areas.h"

/* Ov002_SendHandCardToGrave: C-42 — pass-through with appended literals (14, 0, 0).
 *
 *   sub sp, #8; mov ip, #0; str ip, [sp]; mov r3, #14; str ip, [sp, #4]
 *   bl helper(arg0, arg1, arg2, 14, 0, 0)
 *   add sp, #8; pop
 */

extern void Ov002_QueueHandCardDeparture(int player, Ov002CardWord *card, int flags,
        int destination, int discard,
        int reason);

void Ov002_SendHandCardToGrave(int a, void *b, int c) {
    Ov002_QueueHandCardDeparture(a, b, c, GRAVE, 0, 0);
}
