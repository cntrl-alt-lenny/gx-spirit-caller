struct g3f4 { int f0; int f4; int f8; char _a[20]; int f32; };
extern struct g3f4 data_ov002_022cd314;
extern char data_ov002_022cf0c4[];
extern int func_ov002_021c8400(int player, int slot);

int func_ov002_0220b9a4(void) {
    int self;
    int idx;
    if (data_ov002_022cd314.f8 != 0) {
        return 0;
    }
    self = data_ov002_022cd314.f4;
    idx = data_ov002_022cd314.f32;
    if (*(unsigned short *)(data_ov002_022cf0c4 + (self & 1) * 0x868 + idx * 20) == 0) {
        return 0;
    }
    return func_ov002_021c8400(self, idx) <= 3;
}
