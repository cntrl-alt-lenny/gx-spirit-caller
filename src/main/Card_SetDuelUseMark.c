extern void Card_SetMark(int id, int bit, int enabled);

void Card_SetDuelUseMark(int card, int enabled) {
    Card_SetMark(card, 2, enabled);
}
