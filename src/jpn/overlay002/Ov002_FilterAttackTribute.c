struct G {
    int f0;
    char pad[0x18];
    int f1c;
};
extern struct G gOv002_Battle;
extern int Ov002_CanTribute(int a, int b, int c);

int Ov002_FilterAttackTribute(int arg0, int arg1, int arg2) {
    int sum = arg1 + arg2;
    if (sum <= 4 && Ov002_CanTribute(gOv002_Battle.f0, arg0, sum) != 0) {
        if (arg0 != gOv002_Battle.f0 || gOv002_Battle.f1c != sum)
            return 0x800;
    }
    return 0;
}
