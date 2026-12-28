extern int Card_HasMark(int id, int bit);

int Card_HasPackMark(int card) {
    return Card_HasMark(card, 5);
}
