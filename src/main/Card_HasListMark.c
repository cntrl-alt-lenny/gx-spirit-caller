extern int Card_HasMark(int id, int bit);

int Card_HasListMark(int card) {
    return Card_HasMark(card, 4);
}
