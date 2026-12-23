extern char data_ov004_0220b2a0[];
extern char data_02104acc[];
extern void func_020060f4(int *, int *);
extern unsigned int func_02006148(void);
extern unsigned int func_02006160(void);
extern unsigned int func_02006178(void);
extern int func_ov004_021ce8d8(void);
extern void func_ov004_021ce904(int);
extern void func_ov004_021ce968(void);
extern void func_ov004_021cea44(void);
extern int func_ov004_021cec98(void);

void func_ov004_021ced18(void) {
    char *b = data_ov004_0220b2a0;
    if (*(int *)(b + 0x5c) != 0) return;
    *(int *)(b + 0x234) = 0;
    if (*(int *)(b + 0x224) == 0) {
        if (func_02006178() || func_02006160()) {
            int x, y;
            int row;
            func_020060f4(&x, &y);
            if (y < 62) return;
            if (y >= 166) return;
            if (x < 46) return;
            if (x >= 210) return;
            row = (y - 62) / 26;
            if ((y - 62) % 26 >= 21) return;
            if (row == 3) row += func_ov004_021ce8d8();
            if (func_02006148()) func_ov004_021ce904(row);
            if (*(int *)(b + 0x22c) != row) return;
            *(int *)(b + 0x234) = 1;
            if (func_02006160()) func_ov004_021ce968();
        } else {
            if (*(unsigned short *)(data_02104acc + 0x54) & 1) {
                func_ov004_021ce968();
            } else {
                unsigned int keys = *(unsigned short *)(data_02104acc + 0x56);
                if (keys & 0xc0) {
                    if (keys & 0x40) {
                        int row = *(int *)(b + 0x22c);
                        func_ov004_021ce904(row - 1 - (row == 4));
                    } else if (keys & 0x80) {
                        func_ov004_021ce904(*(int *)(b + 0x22c) + 1);
                    }
                }
            }
        }
    } else {
        if (func_ov004_021cec98()) return;
        if (func_02006178() || func_02006160()) {
            int x, y;
            int row;
            func_020060f4(&x, &y);
            if (y < 62) return;
            if (y >= 166) return;
            if (x < 46) return;
            if (x >= 210) return;
            row = (y - 62) / 26;
            if (row == 3) row += func_ov004_021ce8d8();
            if (*(int *)(b + 0x22c) == row) return;
            if (func_02006160()) func_ov004_021cea44();
        } else {
            if (*(unsigned short *)(data_02104acc + 0x54) & 2)
                func_ov004_021cea44();
        }
    }
}

