extern void Card_SetMark(int id, int bit, int enabled);

void Card_SetPasswordMark(int card, int enabled) {
    Card_SetMark(card, 6, enabled);
}
