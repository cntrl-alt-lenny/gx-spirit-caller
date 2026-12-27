/* Ov002_DrawCards: thunk — tail-call Ov002_QueueDrawCards with r2=0x1.
 *
 *     ldr ip, =
 *     mov r2, #0x1
 *     bx  ip
 */

extern int Ov002_QueueDrawCards(int player, int count, int reason);

int Ov002_DrawCards(int player, int count) {
    return Ov002_QueueDrawCards(player, count, 0x1);
}
