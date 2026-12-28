extern int Ov002_CountFaceUpCardsOfExcept(int player, int cardId, int exceptSlot);

int Ov002_CountFaceUpCards(int cardId) {
    return Ov002_CountFaceUpCardsOfExcept(0, cardId, -1) +
            Ov002_CountFaceUpCardsOfExcept(1, cardId, -1);
}
