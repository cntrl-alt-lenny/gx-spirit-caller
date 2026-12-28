extern void Card_SetMark(int id, int bit, int enabled);

void Card_SetPackMark(int card, int enabled) {
    Card_SetMark(card, 5, enabled);
}
