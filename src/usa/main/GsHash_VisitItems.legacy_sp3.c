#include "../game/buddy_service.h"

extern void DArray_VisitItems(DArray *array, void (*fn)(void *, void *), void *arg);
extern char gGsHashAssertFn[];
extern char gGsHashFileName[];

/* Calls `fn` with every item of the table. */
void GsHash_VisitItems(HashTable *table, void (*fn)(void *, void *), void *arg) {
    int i;

    if (fn == 0) {
        Assert_Fail(gGsHashAssertFn, gGsHashFileName, 0, 0xb6);
    }
    for (i = 0; i < table->bucketCount; i++) {
        DArray_VisitItems(table->buckets[i], fn, arg);
    }
}
