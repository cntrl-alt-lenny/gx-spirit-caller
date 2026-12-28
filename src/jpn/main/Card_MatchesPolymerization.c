/* Name comparison used by the linked-card table. */
extern int Card_HasSameName(int first, int second);

int Card_MatchesPolymerization(int card) {
    return Card_HasSameName(0x12e5, card);
}
