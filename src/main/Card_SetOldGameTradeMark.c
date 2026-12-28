extern void Card_SetMark(int id, int bit, int enabled);

void Card_SetOldGameTradeMark(int card, int enabled) {
    Card_SetMark(card, 7, enabled);
}
