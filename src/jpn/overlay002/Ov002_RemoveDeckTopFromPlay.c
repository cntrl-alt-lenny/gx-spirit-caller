#include "../game/ov002_piles.h"
#include "../game/ov002_queue_moves.h"

/* Ov002_RemoveDeckTopFromPlay: thunk — tail-call Ov002_QueueSendDeckTop with r3=0x1.
 *
 *     ldr ip, =
 *     mov r3, #0x1
 *     bx  ip
 */

void Ov002_RemoveDeckTopFromPlay(int player, int count, int opposingEffect) {
    Ov002_QueueSendDeckTop(player, count, opposingEffect, 0x1);
}
