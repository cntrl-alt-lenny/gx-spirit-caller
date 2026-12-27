/* The original supplies two arguments despite the C wrapper's void prototype. */
#include <runtime/stdio.h>

extern char *GsData_GetReplyField(char *s, char *name);
extern int GsData_FindRequest(int a, int b, int c);
extern void *DArray_GetItem(char *array, int index);
extern void GsData_CompleteRequest(int index, int a, int b, int c, int d);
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
    value = atol(GsData_GetReplyField(arg, data_02101304));
    key = atol(GsData_GetReplyField(arg, data_021012d8));
    text = (int)GsData_GetReplyField(arg, data_0210130c);
    index = GsData_FindRequest(0, key, 0);
    if (index == -1) return;
    entry = DArray_GetItem(data_0219e438, index);
    entry[2] = value;
    GsData_CompleteRequest(index, value > 0, 0, text, 0);
}
