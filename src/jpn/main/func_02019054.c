/* func_02019054: (x + func_02019000(x)) mod 7 — magic-number divide. */

extern int func_02019000(int x);

int func_02019054(int x) {
    int y = x + func_02019000(x);
    return y % 7;
}
