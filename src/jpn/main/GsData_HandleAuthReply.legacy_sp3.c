/* The original supplies two arguments despite the C wrapper's void prototype. */
#include <runtime/stdio.h>

extern char *GsData_GetReplyField(char *s, char *name);
extern int GsData_FindRequest(int a, int b, int c);
struct DArray;
extern void *DArray_GetItem(struct DArray *array, int index);
extern void GsData_CompleteRequest(int index, int result, int modified, char *data, int size);
extern char gGsDataPauthrKey[];
extern char gGsDataLidKey[];
extern char gGsDataErrorMessageKey[];
extern struct DArray *gGsDataRequests;

void GsData_HandleAuthReply(void *arg, int unused1) {
    int value;
    int key;
    int index;
    char *text;
    int *entry;
    value = atol(GsData_GetReplyField(arg, gGsDataPauthrKey));
    key = atol(GsData_GetReplyField(arg, gGsDataLidKey));
    text = GsData_GetReplyField(arg, gGsDataErrorMessageKey);
    index = GsData_FindRequest(0, key, 0);
    if (index == -1) return;
    entry = DArray_GetItem(gGsDataRequests, index);
    entry[2] = value;
    GsData_CompleteRequest(index, value > 0, 0, text, 0);
}
