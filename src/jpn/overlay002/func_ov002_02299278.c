struct State { int pad[2]; int phase; int pad2[112]; int flag; };
extern struct State data_ov002_022cd444;
extern int data_ov002_022d008c[];
extern char data_ov002_022cf1a8[];
extern int func_ov002_021bad9c(int player, int id, int except);
extern int func_ov002_021c9bb4(int arg0);
extern int func_ov002_021c9d34(int arg0);
extern int func_ov002_0227c540(int a);
/* The existing void definition omits the return value tested by this caller. */
extern int func_ov002_0227d570(int self, int arg);
extern int func_ov002_02280870(int arg0);
extern int func_ov002_02285c58(int a);

extern int func_ov002_02285d18(int a, int mode);
extern int func_ov002_022863c0(int player, int *out);
/* The existing pointer parameters represent the integer player used here. */
extern int func_ov002_02297b2c(int thing);
extern int func_ov002_02297c58(int a);
extern int func_ov002_02298cbc(int a, int b, int c);
extern int func_ov002_02298e68(int a);

int func_ov002_02299278(void)
{
    int a = data_ov002_022d008c[0x33b];
    int out;
    int b;
    int result;
    switch (data_ov002_022cd444.phase) {
    case 0:
        data_ov002_022cd444.flag = 0;
        if (data_ov002_022d008c[0x33c] == 0) return 1;
        if (((*(unsigned int *)(data_ov002_022cf1a8 + (a & 1) * 0x868) >> 17) & 1) ||
            !func_ov002_0227c540(a) ||
            (!func_ov002_021c9d34(a) && !func_ov002_021c9bb4(a)) ||
            func_ov002_021bad9c(1-a, 0x1102, -1) > 0) {
            data_ov002_022cd444.phase++;
            return 0;
        }
        if (func_ov002_02298e68(a)) return 0;
        if (func_ov002_021c9d34(a)) {
            b = -1;
            if (func_ov002_0227d570(a, 1) >= 0) {
                b = func_ov002_02285d18(a, 1);
            } else if (func_ov002_02285c58(a)) {
                b = func_ov002_02285d18(a, 0);
            }
            if (b == -1) b = func_ov002_02285d18(a, -1);
            if (b >= 0) {
                if (func_ov002_02298cbc(a, b, 0) == 0) return 0;
            }
        }
        data_ov002_022cd444.phase++;
        return 0;
    case 1:
        if (func_ov002_02280870(a) >= 0) {
            if (func_ov002_02285c58(a)) return 1;
        }
        data_ov002_022cd444.phase++;
        return 0;
    case 2:
        if (func_ov002_02297c58(a)) {
            data_ov002_022cd444.phase = 0;
            return 0;
        }
        data_ov002_022cd444.phase++;
        return 0;
    case 3:
        if (func_ov002_02297b2c(a)) {
            data_ov002_022cd444.phase = 0;
            return 0;
        }
        data_ov002_022cd444.phase++;
        return 0;
    case 4:
        if (!func_ov002_0227c540(a) ||
            ((*(unsigned int *)(data_ov002_022cf1a8 + (a & 1) * 0x868) >> 17) & 1) ||
            (!func_ov002_021c9d34(a) && !func_ov002_021c9bb4(a))) {
            data_ov002_022cd444.phase++;
            return 0;
        }
        b = func_ov002_022863c0(a, &out);
        if (b >= 0 && out == 0) {
            result = func_ov002_02298cbc(a, b, 0);
            if (result == 0) return 0;
            if (result > 0) {
                data_ov002_022cd444.phase = 1;
                return 0;
            }
        }
        return 1;
    default:
        return 1;
    }
}





