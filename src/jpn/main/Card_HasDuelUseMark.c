extern int Card_HasMark(int id, int bit);

int Card_HasDuelUseMark(int card) {
    return Card_HasMark(card, 2);
}
