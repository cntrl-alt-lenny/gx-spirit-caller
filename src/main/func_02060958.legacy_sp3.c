/* The wrapper forwards these two arguments to func_02060cbc. */
#include <runtime/stdio.h>

extern char *func_02060c9c(char *s, char *name);
extern int func_02060b84(int a, int b, int c);
extern void func_02060604(int index, int a, int b, int c, int d);
extern char *strstr(char *haystack, char *needle);
extern char data_021013b4[], data_021013b8[], data_021013bc[];
extern char data_021013c0[], data_021013c8[], data_021013d0[], data_021013d8[];

void func_02060958(char *s, int unused1) {
    int index, n, d, c, b, a;
    char *p;
    a = atol(func_02060c9c(s, data_021013c0));
    b = atol(func_02060c9c(s, data_021013b8));
    c = atol(func_02060c9c(s, data_021013b4));
    d = atol(func_02060c9c(s, data_021013bc));
    index = func_02060b84(1, b, c);
    if (index == -1) return;
    n = atol(func_02060c9c(s, data_021013c8));
    p = strstr(s, data_021013d0);
    if (p == 0) {
        p = data_021013d8;
        n = 0;
    } else {
        p += 6;
    }
    func_02060604(index, a, d, (int)p, n);
}

