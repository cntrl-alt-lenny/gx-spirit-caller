/* The wrapper forwards these two arguments to func_02060c48. */
extern char *func_02060c28(char *s, char *name);
extern int func_020acd0c(const char *s);
extern int func_02060b10(int a, int b, int c);
extern void func_02060590(int index, int a, int b, int c, int d);
extern char *func_020aafd0(char *haystack, char *needle);
extern char data_021012d4[], data_021012d8[], data_021012dc[];
extern char data_021012e0[], data_021012e8[], data_021012f0[], data_021012f8[];

void func_020608e4(char *s) {
    int index, n, d, c, b, a;
    char *p;
    a = func_020acd0c(func_02060c28(s, data_021012e0));
    b = func_020acd0c(func_02060c28(s, data_021012d8));
    c = func_020acd0c(func_02060c28(s, data_021012d4));
    d = func_020acd0c(func_02060c28(s, data_021012dc));
    index = func_02060b10(1, b, c);
    if (index == -1) return;
    n = func_020acd0c(func_02060c28(s, data_021012e8));
    p = func_020aafd0(s, data_021012f0);
    if (p == 0) {
        p = data_021012f8;
        n = 0;
    } else {
        p += 6;
    }
    func_02060590(index, a, d, (int)p, n);
}

