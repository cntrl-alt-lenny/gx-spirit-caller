#include "../game/ov002_piles.h"
#include "../game/ov002_queue_moves.h"

/* Ov002_SendDeckTopToGrave: thunk — tail-call Ov002_QueueSendDeckTop with r3=0x0.
 *
 *     ldr ip, =
 *     mov r3, #0x0
 *     bx  ip
 */

void Ov002_SendDeckTopToGrave(int player, int count, int opposingEffect) {
    Ov002_QueueSendDeckTop(player, count, opposingEffect, 0x0);
}
