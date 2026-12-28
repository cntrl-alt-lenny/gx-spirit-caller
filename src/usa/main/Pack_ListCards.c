/* Return -1 on overflow. An exactly full list has no terminator. */
extern unsigned int Card_GetPack(int id);

int Pack_ListCards(int pack, int *out, int capacity) {
    int card = 4006;
    int count = 0;
    if (capacity == 0) {
        return -1;
    }
    do {
        if (pack == Card_GetPack(card)) {
            if (count >= capacity) {
                return -1;
            }
            out[count] = card;
            count++;
        }
        card++;
    } while (card < 7040);
    if (count < capacity) {
        out[count] = 0;
    }
    return count;
}
