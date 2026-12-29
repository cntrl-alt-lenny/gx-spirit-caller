/* The original supplies two arguments despite the C wrapper's void prototype. */
#include "../game/datagrams.h"
#include "../game/gs_data.h"
#include <runtime/stdio.h>

struct DArray;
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
