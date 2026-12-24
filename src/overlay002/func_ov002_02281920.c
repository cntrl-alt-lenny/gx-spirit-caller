extern int Ov002_CountInDeck(int a, unsigned short b);
extern int Ov002_CountInHand(int a, unsigned short b);
extern int Ov002_CountInGrave(int a, int b);
extern int Ov002_CountSlotMatches(int a, int b);

int func_ov002_02281920(int a, int b) {
    if (Ov002_CountInDeck(a, (unsigned short)b)) return 1;
    if (Ov002_CountInHand(a, (unsigned short)b)) return 1;
    if (Ov002_CountInGrave(a, b)) return 1;
    return Ov002_CountSlotMatches(a, b) != 0;
}
