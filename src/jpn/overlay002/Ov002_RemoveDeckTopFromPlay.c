/* Ov002_RemoveDeckTopFromPlay: thunk — tail-call Ov002_QueueSendDeckTop with r3=0x1.
 *
 *     ldr ip, =
 *     mov r3, #0x1
 *     bx  ip
 */

extern void Ov002_QueueSendDeckTop(int player, int count, int opposingEffect, int flags);

void Ov002_RemoveDeckTopFromPlay(int a, int b, int c) {
    Ov002_QueueSendDeckTop(a, b, c, 0x1);
}
