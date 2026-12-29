#include <runtime/string_compare.h>
/* The wrapper forwards these two arguments to GsData_FindReplyField. */
#include <runtime/stdio.h>

extern char *GsData_GetReplyField(char *s, char *name);
extern int GsData_FindRequest(int a, int b, int c);
extern void GsData_CompleteRequest(int index, int result, int modified, char *data, int size);
extern char gGsDataPidKey[], gGsDataLidKey[], gGsDataModKey[];
extern char gGsDataGetPdrKey[], gGsDataLengthKey[], gGsDataReplyDataKey[], gGsData_EmptyString[];

void GsData_HandleGetDataReply(char *s, int unused1) {
    int index, n, d, c, b, a;
    char *p;
    a = atol(GsData_GetReplyField(s, gGsDataGetPdrKey));
    b = atol(GsData_GetReplyField(s, gGsDataLidKey));
    c = atol(GsData_GetReplyField(s, gGsDataPidKey));
    d = atol(GsData_GetReplyField(s, gGsDataModKey));
    index = GsData_FindRequest(1, b, c);
    if (index == -1) return;
    n = atol(GsData_GetReplyField(s, gGsDataLengthKey));
    p = (char *)strstr((unsigned char *)s, (const unsigned char *)gGsDataReplyDataKey);
    if (p == 0) {
        p = gGsData_EmptyString;
        n = 0;
    } else {
        p += 6;
    }
    GsData_CompleteRequest(index, a, d, p, n);
}

