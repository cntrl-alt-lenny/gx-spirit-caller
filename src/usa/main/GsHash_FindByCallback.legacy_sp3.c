#include "../game/buddy_profiles.h"
#include "../game/buddy_service.h"

extern char gGsHashAssertFn[];
extern char gGsHashFileName[];

/* DArray_FindByCallback over every bucket. */
void *GsHash_FindByCallback(HashTable *table, int (*fn)(void *, void *), void *arg) {
    int i;
    void *r;

    if (fn == 0) {
        Assert_Fail(gGsHashAssertFn, gGsHashFileName, 0, 0xd3);
    }
    for (i = 0; i < table->bucketCount; i++) {
        r = DArray_FindByCallback(table->buckets[i], fn, arg);
        if (r != 0) {
            return r;
        }
    }
    return 0;
}
