/* Ov002_AddDeckCardToHand: thunk — tail-call Ov002_QueueMoveCopyDeckToHand with r2=0x1.
 *
 *     ldr ip, =
 *     mov r2, #0x1
 *     bx  ip
 */

extern int Ov002_QueueMoveCopyDeckToHand(int a, int b, int c);

int Ov002_AddDeckCardToHand(int a, int b) {
    return Ov002_QueueMoveCopyDeckToHand(a, b, 0x1);
}
