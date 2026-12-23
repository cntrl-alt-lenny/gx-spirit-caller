extern int func_020371b8(int, int, int, int);
extern char *func_0202c06c(int id);
extern int func_ov016_021b34dc(void *);
extern int func_ov016_021b3a14(void *);
extern int func_ov016_021b6088(void *);
extern int func_ov016_021b53f0(void *, int, char *);
extern char data_ov016_021b95e0[];
extern char data_ov016_021baa8c[];
extern char data_ov016_021bab04[];
extern char data_ov016_021baad8[];
#define REG_A (*(volatile unsigned int *)0x04000000)
#define REG_B (*(volatile unsigned int *)0x04001000)
int func_ov016_021b31f0(void *arg, int state) {
    unsigned int field;
    int *p = arg;
    switch (state) {
    case 0:
        func_020371b8(0x42, -1, 0, 1);
        return 1;
    case 1:
        p[1] = 1;
        func_020371b8(0x3a, -1, 0, 1);
        field = (REG_B & 0x1f00) >> 8;
        REG_B = (REG_B & ~0x1f00) | ((field & ~0x10) << 8);
        func_ov016_021b34dc(arg);
        field = (REG_B & 0x1f00) >> 8;
        REG_B = (REG_B & ~0x1f00) | ((field & ~4) << 8);
        func_ov016_021b3a14(data_ov016_021baa8c);
        break;
    case 2:
        if (*(int *)(data_ov016_021b95e0 + 0x8c) != 0) {
            field = (REG_A & 0x1f00) >> 8;
            REG_A = (REG_A & ~0x1f00) | ((field & ~6) << 8);
            p[1] = 2;
            field = (REG_B & 0x1f00) >> 8;
            REG_B = (REG_B & ~0x1f00) | ((field & ~0x10) << 8);
            func_ov016_021b34dc(arg);
            field = (REG_B & 0x1f00) >> 8;
            REG_B = (REG_B & ~0x1f00) | ((field & ~4) << 8);
            func_ov016_021b6088(data_ov016_021bab04);
            func_020371b8(0x3a, -1, 0, 1);
        } else {
            func_ov016_021b53f0(data_ov016_021baad8, 1, func_0202c06c(0x6b5));
            func_020371b8(0x43, -1, 0, 1);
        }
        break;
    }
    return 0;
}
