/* Ov002_CountFaceUpCards: sum Ov002_CountFaceUpCardsOfExcept(player, arg0, -1) over both
 * players. */
extern int Ov002_CountFaceUpCardsOfExcept(int player, int cardId, int exceptSlot);
int Ov002_CountFaceUpCards(int arg0) {
    return Ov002_CountFaceUpCardsOfExcept(0, arg0, -1) + Ov002_CountFaceUpCardsOfExcept(1, arg0, -1);
}
