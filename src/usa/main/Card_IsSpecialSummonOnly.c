extern int Card_GetFrame(int a);
extern int func_02030068(int a);

int Card_IsSpecialSummonOnly(int a) {
    switch (Card_GetFrame(a)) {
    case 0:
        return 0;
    case 2:
    case 3:
        return 1;
    }
    return func_02030068(a) > 0;
}
