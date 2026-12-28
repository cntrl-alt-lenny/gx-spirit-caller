/* Name comparison used by the linked-card table. */
extern int Card_HasSameName(int first, int second);

int Card_MatchesDarkMagician(int card) {
    return Card_HasSameName(0xfc9, card);
}
