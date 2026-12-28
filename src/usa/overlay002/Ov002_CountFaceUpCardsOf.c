/* Ov002_CountFaceUpCardsOf: thunk — tail-call Ov002_CountFaceUpCardsOfExcept with r2=~0x0.
 *
 *     ldr ip, =
 *     mvn r2, #0x0
 *     bx  ip
 */

extern int Ov002_CountFaceUpCardsOfExcept(int player, int cardId, int exceptSlot);

int Ov002_CountFaceUpCardsOf(int player, int id) {
    return Ov002_CountFaceUpCardsOfExcept(player, id, -1);
}
