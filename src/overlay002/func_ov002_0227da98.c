/* func_ov002_0227da98: two guard queries then a sum-of-two-queries compare. */
extern int Ov002_CountActiveCardsOf(int player, int code, int arg);
extern int Ov002_CountInHand(int player, int code);
extern int Ov002_CountInDeck(int player, int code);

int func_ov002_0227da98(int arg0) {
    if (Ov002_CountActiveCardsOf(1 - arg0, 0x1256, -1) != 0) return 0;
    if (Ov002_CountActiveCardsOf(arg0, 0x144d, -1) != 0) return 2;
    return (Ov002_CountInHand(arg0, 0x144d) + Ov002_CountInDeck(arg0, 0x144d)) <= 0;
}
