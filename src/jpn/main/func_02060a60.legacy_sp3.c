/* The original supplies two arguments despite the C wrapper's void prototype. */
#include <runtime/stdio.h>

extern char *func_02060c28(char *s, char *name);
extern int func_02060b10(int a, int b, int c);
extern void *DArray_GetItem(char *s, int index);
extern void func_02060590(int index, int a, int b, int c, int d);
extern char data_02101304[];
extern char data_021012d8[];
extern char data_0210130c[];
extern char *data_0219e438;

void func_02060a60(void *arg, int unused1) {
    int value;
    int key;
    int index;
    int text;
    int *entry;
    value = atol(func_02060c28(arg, data_02101304));
    key = atol(func_02060c28(arg, data_021012d8));
    text = (int)func_02060c28(arg, data_0210130c);
    index = func_02060b10(0, key, 0);
    if (index == -1) return;
    entry = DArray_GetItem(data_0219e438, index);
    entry[2] = value;
    func_02060590(index, value > 0, 0, text, 0);
}
