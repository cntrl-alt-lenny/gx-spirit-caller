#include "../game/ov002_piles.h"
#include "../game/ov002_queue_moves.h"

/* Ov002_DrawCards: thunk — tail-call Ov002_QueueDrawCards with r2=0x1.
 *
 *     ldr ip, =
 *     mov r2, #0x1
 *     bx  ip
 */

int Ov002_DrawCards(int player, int count) {
    return Ov002_QueueDrawCards(player, count, 0x1);
}
