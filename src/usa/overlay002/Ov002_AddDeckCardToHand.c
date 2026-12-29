#include "../game/ov002_piles.h"
#include "../game/ov002_queue_moves.h"

/* Ov002_AddDeckCardToHand: thunk — tail-call Ov002_QueueMoveCopyDeckToHand with r2=0x1.
 *
 *     ldr ip, =
 *     mov r2, #0x1
 *     bx  ip
 */

struct Ov002CardWord;

int Ov002_AddDeckCardToHand(int player, void *card) {
    return Ov002_QueueMoveCopyDeckToHand(player, card, 0x1);
}
