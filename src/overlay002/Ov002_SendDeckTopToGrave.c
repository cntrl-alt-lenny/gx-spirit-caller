/* Ov002_SendDeckTopToGrave: thunk — tail-call Ov002_QueueSendDeckTop with r3=0x0.
 *
 *     ldr ip, =
 *     mov r3, #0x0
 *     bx  ip
 */

extern void Ov002_QueueSendDeckTop(int player, int count, int opposingEffect, int flags);

void Ov002_SendDeckTopToGrave(int a, int b, int c) {
    Ov002_QueueSendDeckTop(a, b, c, 0x0);
}
