#include "../game/datagrams.h"
#include "../game/gs_data.h"
#include <runtime/stdio.h>

extern char gGsDataSetPdrKey[], gGsDataPidKey[], gGsDataLidKey[], gGsDataModKey[];

void GsData_HandleSetDataReply(char *s, int unused1) {
    int a, b, c, d, index;
    a = atol(GsData_GetReplyField(s, gGsDataSetPdrKey));
    b = atol(GsData_GetReplyField(s, gGsDataPidKey));
    c = atol(GsData_GetReplyField(s, gGsDataLidKey));
    d = atol(GsData_GetReplyField(s, gGsDataModKey));
    index = GsData_FindRequest(2, c, b);
    if (index == -1) return;
    GsData_CompleteRequest(index, a, d, 0, 0);
}
