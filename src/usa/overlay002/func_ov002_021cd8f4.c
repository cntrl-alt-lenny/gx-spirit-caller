typedef struct { unsigned short flags, kind, id; unsigned char pad[0x806]; int active; int state; } State;
extern State data_ov002_022ce870;
extern char data_ov002_022cf0a0[];
extern char data_ov002_022cf0a8[];
extern unsigned int func_ov002_021b939c(int id);
extern int func_ov002_021b98d4(int player, int id);
extern int func_ov002_021b9950(unsigned int a, unsigned int b);
extern void func_ov002_021c2b74(int player, unsigned short id);
extern void func_ov002_021c2c54(int player, unsigned short id);
extern int func_ov002_0229acd0(int a, int b, int c, int d);
extern int func_ov002_0229c6e8(int arg);

void func_ov002_021cd8f4(void) {
    int f = (data_ov002_022ce870.flags & 0x8000) ? 1 : 0;
    int t;
    int v = data_ov002_022ce870.id;
    t = data_ov002_022ce870.kind;
    int u;
    if (v == 0) u = 0;
    else u = (unsigned short)(func_ov002_021b939c(v) >> 16);
    switch (data_ov002_022ce870.state) {
    case 0:
        if (t == 14) {
            if (func_ov002_021b98d4(f, v) != *(int *)(data_ov002_022cf0a0 + (f & 1) * 0x868) - 1) {
                func_ov002_021c2b74(f, (unsigned short)v);
                func_ov002_0229acd0(0x16, f, t, v);
            }
        }
        if (t == 15) {
            if (func_ov002_021b9950(f, v) != *(int *)(data_ov002_022cf0a8 + (f & 1) * 0x868) - 1) {
                func_ov002_021c2c54(f, (unsigned short)v);
                func_ov002_0229acd0(0x16, f, t, v);
            }
        }
        data_ov002_022ce870.state = data_ov002_022ce870.state + 1;
        break;
    case 1:
        if (func_ov002_0229c6e8(0x16) != 0) return;
        func_ov002_0229acd0(7, f, t, u);
        data_ov002_022ce870.state = data_ov002_022ce870.state + 1;
        break;
    case 2:
        if (func_ov002_0229c6e8(7) == 0) data_ov002_022ce870.active = 0;
        break;
    }
}



