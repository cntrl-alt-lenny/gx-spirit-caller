#include <runtime/stdio.h>

extern char *func_02060c28(char *s, char *name);
extern int func_02060b10(int a, int b, int c);
extern void func_02060590(int index, int a, int b, int c, int d);
extern char data_021012cc[], data_021012d4[], data_021012d8[], data_021012dc[];

void func_02060840(char *s, int unused1) {
    int a, b, c, d, index;
    a = atol(func_02060c28(s, data_021012cc));
    b = atol(func_02060c28(s, data_021012d4));
    c = atol(func_02060c28(s, data_021012d8));
    d = atol(func_02060c28(s, data_021012dc));
    index = func_02060b10(2, c, b);
    if (index == -1) return;
    func_02060590(index, a, d, 0, 0);
}
