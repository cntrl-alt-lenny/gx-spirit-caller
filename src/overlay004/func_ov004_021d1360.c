extern void func_0201cd1c(int a, void *b, int c);
extern void func_02037208(int a, int b, int c, int d);
extern void func_ov004_021d0530(int a);
typedef struct {
    char pad0[0x44];
    int unk44;
    char pad48[0xc];
    int step;
    char pad58[0x3c1c];
    int unk3c74;
} State;
extern State data_ov004_0220b500;

void func_ov004_021d1360(void) {
    State *b = &data_ov004_0220b500;
    short buf[2];
    buf[0] = 15;
    buf[1] = 1;
    func_0201cd1c(6, buf, 4);
    data_ov004_0220b500.unk3c74 = 1;
    func_02037208(58, -1, 0, 1);
    if (b->unk44 != 0) {
        b->step = 16;
        return;
    }
    func_ov004_021d0530(223);
}
