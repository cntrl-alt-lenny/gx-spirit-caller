/* Ov002_AddDeckCardToHand: thunk — tail-call Ov002_QueueMoveCopyDeckToHand with r2=0x1.
 *
 *     ldr ip, =
 *     mov r2, #0x1
 *     bx  ip
 */

struct Ov002CardWord;
extern int Ov002_QueueMoveCopyDeckToHand(int player, struct Ov002CardWord *card, int show);

int Ov002_AddDeckCardToHand(int a, void *b) {
    return Ov002_QueueMoveCopyDeckToHand(a, b, 0x1);
}
