extern int Card_GetFrame(int id);
extern int func_020300bc(int a);

int Card_IsSpecialSummonOnly(int card) {
    switch (Card_GetFrame(card)) {
    case 0:
        return 0;
    case 2:
    case 3:
        return 1;
    }
    return func_020300bc(card) > 0;
}
