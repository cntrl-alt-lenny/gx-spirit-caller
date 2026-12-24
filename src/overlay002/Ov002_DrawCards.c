/* Ov002_DrawCards: thunk — tail-call Ov002_QueueDrawCards with r2=0x1.
 *
 *     ldr ip, =
 *     mov r2, #0x1
 *     bx  ip
 */

extern int Ov002_QueueDrawCards(int a, int b, int c);

int Ov002_DrawCards(int a, int b) {
    return Ov002_QueueDrawCards(a, b, 0x1);
}
