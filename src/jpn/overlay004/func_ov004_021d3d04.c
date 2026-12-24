#include "../game/ov004_core.h"

extern char *func_ov004_021d37d4(void);
extern int func_02051a3c(int a0, int a1, int a2);
extern char data_ov004_02209d28[];
extern char data_0210586c[];


int func_ov004_021d3d04(int arg0) {
    int value;
    int flag;
    int other;
    int result;
    func_ov004_021d37d4();
    value = func_02051a3c(arg0, (int)data_ov004_02209d28, 1);
    if (data_ov004_0220b2a0.choices[2] != 0 && value >= 1000)
        flag = 1;
    else
        flag = 0;
    value %= 1000;
    if (flag) return 50;
    other = *(unsigned short *)(data_0210586c + 0x58);
    result = 100 - (value - other >= 0 ? value - other : -(value - other)) * 10;
    if (value <= 10 && other <= 10) return result;
    if ((value - other < 0 ? -(value - other) : value - other) > 5) result = 0;
    return result;
}
