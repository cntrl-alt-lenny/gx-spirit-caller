extern void Card_SetMark(int id, int bit, int enabled);

void Card_SetListMark(int card, int enabled) {
    Card_SetMark(card, 4, enabled);
}
