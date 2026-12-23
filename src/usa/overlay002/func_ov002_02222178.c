struct ce288 {
    char pad[0x5a8];
    int f5a8;
    int f5ac;
};
extern struct ce288 data_ov002_022ce1a8;
extern int func_ov002_021e0f5c();

int func_ov002_02222178(int *p) {
    switch (data_ov002_022ce1a8.f5a8) {
    case 0x80:
        data_ov002_022ce1a8.f5ac = p[5];
    case 0x7f:
        if (data_ov002_022ce1a8.f5ac == 0) {
            return 0;
        }
        func_ov002_021e0f5c((unsigned)(*(unsigned short *)((char *)p + 2) << 31) >> 31, 1);
        data_ov002_022ce1a8.f5ac -= 1;
        return 0x7f;
    default:
        return 0;
    }
}
