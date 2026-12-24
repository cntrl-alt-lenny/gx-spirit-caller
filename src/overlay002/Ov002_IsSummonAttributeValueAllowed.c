extern unsigned int Card_GetAttribute(int id);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountEnabledCardsWithCounter(int self, int arg1, int arg2);

int Ov002_IsSummonAttributeValueAllowed(int arg0, int arg1) {
    if (arg1 != Card_GetAttribute(0x1ae2)) {
        if (Ov002_CountActiveCards(0x1ae2) != 0) return 0;
    }
    if (arg1 != Card_GetAttribute(0x1ae3)) {
        if (Ov002_CountActiveCards(0x1ae3) != 0) return 0;
    }
    if (arg1 != Card_GetAttribute(0x1ae4)) {
        if (Ov002_CountActiveCards(0x1ae4) != 0) return 0;
    }
    if (arg1 != Card_GetAttribute(0x1ae5)) {
        if (Ov002_CountActiveCards(0x1ae5) != 0) return 0;
    }
    if (arg1 != Card_GetAttribute(0x1ae6)) {
        if (Ov002_CountActiveCards(0x1ae6) != 0) return 0;
    }
    if (arg1 != Card_GetAttribute(0x1ae7)) {
        if (Ov002_CountActiveCards(0x1ae7) != 0) return 0;
    }
    if (Ov002_CountEnabledCardsWithCounter(1 - arg0, 0x197d, arg1) != 0) return 0;
    return 1;
}

