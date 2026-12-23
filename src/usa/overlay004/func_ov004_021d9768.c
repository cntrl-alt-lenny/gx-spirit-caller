extern char data_ov004_0220b2a0[];
typedef struct { char pad[0x54]; unsigned short pressed, repeat; } Input;
extern Input data_02104acc;
extern unsigned int func_02006178(void);
extern unsigned int func_02006160(void);
extern unsigned int func_02006148(void);
extern void func_020060f4(int *out_a, int *out_b);
extern void func_ov004_021d9510(int arg0);
extern void func_ov004_021d9564(void);
extern void func_ov004_021d95b4(void);
extern int func_ov004_021d95fc(void);
extern int func_ov004_021d9734(void);
void func_ov004_021d9768(void) {
    char *b = data_ov004_0220b2a0;
    if (*(int *)(b+0x5c)) return;
    *(int *)(b+0x234) = 0;
    *(int *)(b+0xa0) = 0;
    if (*(int *)(b+0x224) == 0) {
        if (func_02006178() || func_02006160()) {
            int x,y;
            func_020060f4(&x,&y);
            if (y >= 0x58 && y < 0x8c && x >= 0x2e && x < 0xd2) {
                int row = (y-0x58)/26;
                if ((y-0x58)%26 < 21) {
                    if (func_02006148()) func_ov004_021d9510(row);
                    if (*(int *)(b+0x22c) == row) {
                        *(int *)(b+0x234) = 1;
                        if (func_02006160()) func_ov004_021d9564();
                    }
                }
            }
        } else {
            if (data_02104acc.pressed & 1) func_ov004_021d9564();
            else if (data_02104acc.repeat & 0xc0) {
                if (data_02104acc.repeat & 0x40) func_ov004_021d9510(0);
                else if (data_02104acc.repeat & 0x80) func_ov004_021d9510(1);
            }
        }
        *(int *)(b+0xa0) = func_ov004_021d95fc();
    } else {
        if (func_ov004_021d9734()) return;
        if (func_02006178() || func_02006160()) {
            int x,y;
            func_020060f4(&x,&y);
            if (y < 0x58 || y >= 0x8c || x < 0x2e || x >= 0xd2) return;
            if (*(int *)(b+0x22c) == (y-0x58)/26) return;
            if (!func_02006160()) return;
            func_ov004_021d95b4();
        } else {
            if (!(data_02104acc.pressed & 2)) return;
            func_ov004_021d95b4();
        }
    }
}
