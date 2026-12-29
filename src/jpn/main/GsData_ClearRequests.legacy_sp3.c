#include "../game/data_strings.h"

#include "../game/network_tables.h"

struct DArray;
extern struct DArray *gGsDataRequests;
extern signed char gGsDataClosedMessageXorKey[];
extern int DArray_GetCount(void *array);
extern void DArray_FreeArray(struct DArray *array);
extern void GsData_XorWithKey(signed char *buf, int len);
extern void GsData_CompleteRequest(int index, int result, int modified, char *data, int size);

/* Reports every pending request as closed, passing each one a freshly
 * decrypted copy of the message, then frees the request list. */
void GsData_ClearRequests(void) {
    ClosedMessage buffer;
    ClosedMessage initial;
    int i;
    if (gGsDataRequests == 0) return;
    i = DArray_GetCount(gGsDataRequests) - 1;
    if (i >= 0) {
        initial = gGsDataClosedMessageEncoded;
        do {
            buffer = initial;
            gGsDataXorKey = gGsDataClosedMessageXorKey;
            GsData_XorWithKey((signed char *)buffer.bytes, 15);
            GsData_CompleteRequest(i, 0, 0, (char *)buffer.bytes, 0);
        } while (--i >= 0);
    }
    DArray_FreeArray(gGsDataRequests);
    gGsDataRequests = 0;
}
