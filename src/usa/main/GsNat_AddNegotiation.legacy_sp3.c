/* Adds an empty record of 0x40 bytes to the list of negotiations and returns it. The list is made on
 * first use; GsNat_CloseEntrySocket is called for each record that leaves it. */

#include "game/types.h"

struct DArray;
extern struct DArray *gGsNatNegotiations;
extern void GsNat_CloseEntrySocket(void *item);

extern void DArray_AppendItem(struct DArray *array, void *item);
extern void *DArray_GetItem(struct DArray *array, int index);
extern int DArray_GetCount(void *array);
extern void *DArray_CreateArray(int elemSize, int count, void (*disposeItem)(void *item));

struct GsNatNegotiation *GsNat_AddNegotiation(void)
{
    u32 buf[0x10] = {0};
    int r;

    if (gGsNatNegotiations == 0)
        gGsNatNegotiations = DArray_CreateArray(0x40, 4, GsNat_CloseEntrySocket);

    DArray_AppendItem(gGsNatNegotiations, buf);
    r = DArray_GetCount(gGsNatNegotiations);
    return DArray_GetItem(gGsNatNegotiations, r - 1);
}
