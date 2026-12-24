struct A {
    unsigned short f0;
    unsigned short f2;
    unsigned short f4;
    char pad[0x806];
    int f80c;
    int f810;
};
extern struct A data_ov002_022ce870;
extern int func_ov002_0229acd0(int a, int b, int c, int d);
extern int Ov002_IsScreenCommandBusy(int arg);
extern void func_ov002_021b0afc(int a, int b);

void Ov002_CommandShowChainLink(void) {
    int flag = (data_ov002_022ce870.f0 & 0x8000) ? 1 : 0;
    unsigned int x = data_ov002_022ce870.f2;
    unsigned int y = data_ov002_022ce870.f4;
    if (data_ov002_022ce870.f810 == 0) {
        func_ov002_0229acd0(0x2e, flag, x, y);
        func_ov002_021b0afc(0x25, y);
        data_ov002_022ce870.f810++;
        return;
    }
    if (Ov002_IsScreenCommandBusy(0x2e) == 0) {
        data_ov002_022ce870.f80c = 0;
    }
}
