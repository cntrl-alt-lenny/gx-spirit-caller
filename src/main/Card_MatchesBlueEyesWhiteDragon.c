/* Name comparison used by the linked-card table. */
extern int Card_HasSameName(int first, int second);

int Card_MatchesBlueEyesWhiteDragon(int card) {
    return Card_HasSameName(0xfa7, card);
}
