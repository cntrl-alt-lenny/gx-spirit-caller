/* Name comparison used by the linked-card table. */
extern int Card_HasSameName(int first, int second);

int Card_MatchesHarpieLady(int card) {
    return Card_HasSameName(0xfe4, card);
}
