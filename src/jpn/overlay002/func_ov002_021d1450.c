struct A {
    short pad0;
    unsigned short f2;
    char pad[0x808];
    int f80c;
    int f810;
};
struct B {
    char pad[0xdc];
    unsigned int fdc;
};
extern struct A data_ov002_022ce870;
extern struct B data_ov002_022d008c;
extern void func_ov002_0229acd0(int a, int b, int c, int d);
extern int func_ov002_0229c6e8(int arg);

void func_ov002_021d1450(void) {
    data_ov002_022d008c.fdc = data_ov002_022ce870.f2;
    if (data_ov002_022ce870.f810 == 0) {
        data_ov002_022ce870.f810++;
        func_ov002_0229acd0(6, data_ov002_022d008c.fdc, 0, 0);
        return;
    }
    if (func_ov002_0229c6e8(6) == 0) {
        func_ov002_0229acd0(0x24, 0, 0, 0);
        data_ov002_022ce870.f80c = 0;
    }
}
