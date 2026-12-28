extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountActiveCards(int id);

/* Count the active copies of a card. Bit 0 of immunity leaves out player's own copies, bit 1 the
 * opponent's. */
int Ov002_CountActiveCardsExceptSides(int cardId, int player, int immunity) {
    if (immunity != 0) {
        int count = 0;
        if ((immunity & 1) <= 0) {
            count += Ov002_CountActiveCardsOf(player, cardId, -1);
        }
        if ((immunity & 2) <= 0) {
            count += Ov002_CountActiveCardsOf(1 - player, cardId, -1);
        }
        return count;
    }
    return Ov002_CountActiveCards(cardId);
}
