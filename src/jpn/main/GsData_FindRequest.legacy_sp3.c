#include "../game/datagrams.h"

struct DArray;
extern struct DArray *gGsDataRequests;

int GsData_FindRequest(int a, int b, int c) {
    int *e;
    int i;

    if (gGsDataRequests == 0) {
        return -1;
    }
    for (i = 0; i < DArray_GetCount(gGsDataRequests); i++) {
        e = DArray_GetItem(gGsDataRequests, i);
        if (e[0] == a && e[1] == b && e[2] == c) {
            return i;
        }
    }
    return -1;
}
