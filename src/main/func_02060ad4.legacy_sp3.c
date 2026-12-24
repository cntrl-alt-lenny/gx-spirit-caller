/* The original supplies two arguments despite the C wrapper's void prototype. */
#include <runtime/stdio.h>

extern char *func_02060c9c(char *s, char *name);
extern int func_02060b84(int a, int b, int c);
extern void *DArray_GetItem(char *s, int index);
extern void func_02060604(int index, int a, int b, int c, int d);
extern char data_021013e4[];
extern char data_021013b8[];
extern char data_021013ec[];
extern char *data_0219e518;

void func_02060ad4(void *arg, int unused1) {
    int value;
    int key;
    int index;
    int text;
    int *entry;
    value = atol(func_02060c9c(arg, data_021013e4));
    key = atol(func_02060c9c(arg, data_021013b8));
    text = (int)func_02060c9c(arg, data_021013ec);
    index = func_02060b84(0, key, 0);
    if (index == -1) return;
    entry = DArray_GetItem(data_0219e518, index);
    entry[2] = value;
    func_02060604(index, value > 0, 0, text, 0);
}
