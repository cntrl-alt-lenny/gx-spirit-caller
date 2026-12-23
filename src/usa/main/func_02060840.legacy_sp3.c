extern char *func_02060c28(char *s, char *name);
extern int func_020acd0c(const char *s);
extern int func_02060b10(int a, int b, int c);
extern void func_02060590(int index, int a, int b, int c, int d);
extern char data_021012cc[], data_021012d4[], data_021012d8[], data_021012dc[];

void func_02060840(char *s) {
    int a, b, c, d, index;
    a = func_020acd0c(func_02060c28(s, data_021012cc));
    b = func_020acd0c(func_02060c28(s, data_021012d4));
    c = func_020acd0c(func_02060c28(s, data_021012d8));
    d = func_020acd0c(func_02060c28(s, data_021012dc));
    index = func_02060b10(2, c, b);
    if (index == -1) return;
    func_02060590(index, a, d, 0, 0);
}
