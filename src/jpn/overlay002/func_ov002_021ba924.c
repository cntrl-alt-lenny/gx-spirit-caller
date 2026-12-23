extern int data_ov002_022cd314[];
extern char data_ov002_022cd3d8[];
extern char data_ov002_022cd3ec[];
extern char data_ov002_022cf08c[];
extern unsigned int data_ov002_022d008c[];
extern void *func_ov002_021c9310(int player, int kind, int extra);
extern int func_ov002_021ba444(int player, int *p);
extern int func_ov002_021ba350(int player, int *p);
extern int func_ov002_021c2af4(int player, int *arg1);
extern int func_ov002_021c3070(int player, int *p);
extern int func_ov002_021c3714(int player, int *p);
extern void func_ov002_021b21bc(void *p);
extern void func_ov002_021b1da0(int a0, int a1);
extern void func_ov002_021ba908(void *p);

void func_ov002_021ba924(int player, int kind, int extra) {
    void *p = func_ov002_021c9310(player, kind, extra);
    int sum;
    switch (kind) {
    case 12:
        func_ov002_021ba444(player, p);
        return;
    case 13:
        func_ov002_021ba350(player, p);
        return;
    case 14:
        func_ov002_021c2af4(player, p);
        func_ov002_021b21bc(p);
        return;
    case 15:
        func_ov002_021c3070(player, p);
        func_ov002_021b21bc(p);
        return;
    case 11:
        func_ov002_021c3714(player, p);
        return;
    }
    sum = kind + extra;
    if (sum > 10) {
        func_ov002_021ba908(player == data_ov002_022cd314[0] && kind == data_ov002_022cd314[7] ? data_ov002_022cd3d8 : data_ov002_022cd3ec);
    } else {
        func_ov002_021b1da0(player, sum);
        func_ov002_021ba908(data_ov002_022cf08c + (player & 1) * 0x868 + 0x30 + sum * 0x14);
        data_ov002_022d008c[0x35] &= ~(1 << (extra + (kind + (player << 4))));
    }
}

