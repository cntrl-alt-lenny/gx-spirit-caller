extern int Card_GetOwnedCount(int a);
extern void Card_SetOwnedCount(int a, int b);
extern int Card_WasObtained(int a);
extern void Card_SetNew(int a, int b);
extern void Card_SetObtained(int a, int b);

void Card_Give(int arg0, int arg1) {
    int v = Card_GetOwnedCount(arg0);
    int sum = arg1 + v;

    if (sum > 9) {
        sum = 9;
    }
    Card_SetOwnedCount(arg0, sum);

    if (Card_WasObtained(arg0) == 0) {
        Card_SetNew(arg0, 1);
    }
    Card_SetObtained(arg0, 1);
}
