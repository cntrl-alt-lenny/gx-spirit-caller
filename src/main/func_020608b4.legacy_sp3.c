#include <runtime/stdio.h>

extern char *GsData_GetReplyField(char *s, char *name);
extern int GsData_FindRequest(int a, int b, int c);
extern void GsData_CompleteRequest(int index, int a, int b, int c, int d);
extern char data_021013ac[], data_021013b4[], data_021013b8[], data_021013bc[];

void func_020608b4(char *s, int unused1) {
    int a, b, c, d, index;
    a = atol(GsData_GetReplyField(s, data_021013ac));
    b = atol(GsData_GetReplyField(s, data_021013b4));
    c = atol(GsData_GetReplyField(s, data_021013b8));
    d = atol(GsData_GetReplyField(s, data_021013bc));
    index = GsData_FindRequest(2, c, b);
    if (index == -1) return;
    GsData_CompleteRequest(index, a, d, 0, 0);
}
