extern int Card_GetFrame(int id);
extern int Card_GetSpecialSummonOnlyKind(int a);

int Card_IsSpecialSummonOnly(int card) {
    switch (Card_GetFrame(card)) {
    case 0:
        return 0;
    case 2:
    case 3:
        return 1;
    }
    return Card_GetSpecialSummonOnlyKind(card) > 0;
}
