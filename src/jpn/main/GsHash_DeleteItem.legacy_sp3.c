#include "../game/buddy_service.h"

extern char gGsHashTableAssertText[];
extern char gGsHashFileName[];

/* Returns 1 if the item was in the table. */
int GsHash_DeleteItem(HashTable *table, void *key) {
    int bucket;
    int index;

    if (table == 0) {
        Assert_Fail(gGsHashTableAssertText, gGsHashFileName, 0, 0x82);
    }
    if (table == 0) {
        return 0;
    }
    bucket = table->hash(key, table->bucketCount);
    index = DArray_FindIndex(table->buckets[bucket], key, table->compare, 0, 0);
    if (index == -1) {
        return 0;
    }
    DArray_DeleteItem(table->buckets[bucket], index);
    return 1;
}
