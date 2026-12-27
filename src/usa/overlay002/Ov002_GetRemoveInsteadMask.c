extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountActiveCardsOf(int player, int id, int except);

int Ov002_GetRemoveInsteadMask(void) {
    int flags = 0;
    if (Ov002_CountActiveCards(0x1332) != 0) {
        return 1;
    }
    if (Ov002_CountActiveCards(0x1a27) != 0) {
        return 1;
    }
    if (Ov002_CountActiveCards(0x1a1a) != 0) {
        return 1;
    }
    if (Ov002_CountActiveCards(0x1a33) != 0) {
        flags |= 2;
    }
    if (Ov002_CountActiveCardsOf(0, 0x1444, -1) != 0) {
        flags |= 4;
    }
    if (Ov002_CountActiveCardsOf(1, 0x1444, -1) != 0) {
        flags |= 8;
    }
    return flags;
}
