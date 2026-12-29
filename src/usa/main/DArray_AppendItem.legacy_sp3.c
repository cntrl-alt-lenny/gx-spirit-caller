#include "../game/buddy_profiles.h"
#include "../game/buddy_service.h"

extern char gDArrayFileName[];
extern char gDArrayAssertArray[];

void DArray_AppendItem(DArray *array, void *item) {
    if (array == 0) {
        Assert_Fail(gDArrayAssertArray, gDArrayFileName, 0, 0xa0);
    }
    if (array == 0) return;
    DArray_InsertItem(array, item, array->count);
}
