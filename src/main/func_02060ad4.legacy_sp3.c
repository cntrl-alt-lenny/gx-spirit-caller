/* The original supplies two arguments despite the C wrapper's void prototype. */
#include <runtime/stdio.h>

extern char *GsData_GetReplyField(char *s, char *name);
extern int GsData_FindRequest(int a, int b, int c);
extern void *DArray_GetItem(char *array, int index);
extern void GsData_CompleteRequest(int index, int a, int b, int c, int d);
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
    value = atol(GsData_GetReplyField(arg, data_021013e4));
    key = atol(GsData_GetReplyField(arg, data_021013b8));
    text = (int)GsData_GetReplyField(arg, data_021013ec);
    index = GsData_FindRequest(0, key, 0);
    if (index == -1) return;
    entry = DArray_GetItem(data_0219e518, index);
    entry[2] = value;
    GsData_CompleteRequest(index, value > 0, 0, text, 0);
}
