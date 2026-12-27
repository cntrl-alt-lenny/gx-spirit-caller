/* The wrapper forwards these two arguments to GsData_FindReplyField. */
#include <runtime/stdio.h>

extern char *GsData_GetReplyField(char *s, char *name);
extern int GsData_FindRequest(int a, int b, int c);
extern void GsData_CompleteRequest(int index, int a, int b, int c, int d);
extern char *strstr(char *haystack, char *needle);
extern char data_021013b4[], data_021013b8[], data_021013bc[];
extern char data_021013c0[], data_021013c8[], data_021013d0[], data_021013d8[];

void GsData_HandleGetDataReply(char *s, int unused1) {
    int index, n, d, c, b, a;
    char *p;
    a = atol(GsData_GetReplyField(s, data_021013c0));
    b = atol(GsData_GetReplyField(s, data_021013b8));
    c = atol(GsData_GetReplyField(s, data_021013b4));
    d = atol(GsData_GetReplyField(s, data_021013bc));
    index = GsData_FindRequest(1, b, c);
    if (index == -1) return;
    n = atol(GsData_GetReplyField(s, data_021013c8));
    p = strstr(s, data_021013d0);
    if (p == 0) {
        p = data_021013d8;
        n = 0;
    } else {
        p += 6;
    }
    GsData_CompleteRequest(index, a, d, (int)p, n);
}

