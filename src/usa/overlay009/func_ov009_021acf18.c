extern int func_020221e0(unsigned int idx, unsigned int v);
extern int func_020221f8(int idx);
extern int func_0202b6f8(int key);
extern int func_020371b8(int a0, int a1, int a2, int a3);
extern int func_ov009_021aa3c8(int *o, unsigned int mode);
extern int func_ov009_021ad0dc(int dummy, int a);
extern int func_ov009_021ad124(int a, int b);
extern char data_02103fcc[];
extern unsigned int data_02104e6c[];
extern unsigned short data_0210586c[];
extern int data_ov009_021adaec[];
extern int data_ov009_021adb20[];
int func_ov009_021acf18(int *o) {
    unsigned int digits = o[6];
    int value = 0;
    int factor = 1;
    int i;
    o[8] = -1;
    o[12] = 0;
    for (i = 0; i < 8; i++) {
        int digit = digits & 15;
        if (digit == 15) {
            func_020371b8(0x43, -1, 0, 1);
            return 0;
        }
        value += digit * factor;
        factor *= 10;
        digits >>= 4;
    }
    func_020371b8(0x3a, -1, 0, 1);
    if (value == 0x02a45120 && data_02104e6c[0x24a] >= 45) {
        func_020221e0(0, func_020221f8(0) | 1);
        *(int *)(data_02103fcc + 0x24) = 1;
        return 1;
    }
    o[8] = func_0202b6f8(value);
    o[0] = 0;
    if (o[8] > 0 && func_ov009_021ad0dc((int)o, o[8]) != 0) {
        o[0] = func_ov009_021ad124((int)o, o[8]);
        if (((data_02104e6c[0x299] & 0x1f00000) >> 20) == 13) {
            int reduction = 0;
            switch (data_0210586c[0x70]) {
            case 0: reduction = 4; break;
            case 1: reduction = 9; break;
            case 2: reduction = 15; break;
            }
            o[0] = o[0] * (100 - reduction) / 100;
        }
    }
    o[10] = 1;
    func_ov009_021aa3c8(data_ov009_021adaec, 2);
    data_ov009_021adb20[0] = 1;
    data_ov009_021adb20[1] = 0;
    func_020371b8(0x98, -1, 0, 1);
    return 0;
}
