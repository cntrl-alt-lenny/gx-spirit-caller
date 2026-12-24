/* func_ov002_0227d4ec: 4-arg dispatch — `arg4 ? T1(...) : T2(...)`. */

extern int Ov002_CanTributeForSummon(int a, int b, int c);
extern int Ov002_CanTribute(int a, int b, int c);

int func_ov002_0227d4ec(int a, int b, int c, int d) {
    if (d != 0) return Ov002_CanTributeForSummon(a, b, c);
    return Ov002_CanTribute(a, b, c);
}
