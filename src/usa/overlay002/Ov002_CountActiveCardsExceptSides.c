extern int Ov002_CountActiveCardsOf(int a, int b, int c);
extern int Ov002_CountActiveCards(int);

int Ov002_CountActiveCardsExceptSides(int a0, int a1, int a2) {
    int sum;
    if (a2 == 0)
        goto zero_case;
    sum = 0;
    if ((a2 & 1) > 0)
        goto skip1;
    sum += Ov002_CountActiveCardsOf(a1, a0, sum - 1);
skip1:
    if ((a2 & 2) > 0)
        goto skip2;
    sum += Ov002_CountActiveCardsOf(1 - a1, a0, -1);
skip2:
    return sum;
zero_case:
    return Ov002_CountActiveCards(a0);
}
