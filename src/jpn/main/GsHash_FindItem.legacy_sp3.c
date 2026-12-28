#include "../game/buddy_service.h"

extern char gGsHashTableAssertText[];
extern char gGsHashFileName[];

/* `key` is an item of which only the members count that the hash and compare functions read. */
void *GsHash_FindItem(HashTable *table, void *key) {
    int bucket;
    int index;

    if (table == 0) {
        Assert_Fail(gGsHashTableAssertText, gGsHashFileName, 0, 0x94);
    }
    if (table == 0) {
        return 0;
    }
    bucket = table->hash(key, table->bucketCount);
    index = DArray_FindIndex(table->buckets[bucket], key, table->compare, 0, 0);
    if (index == -1) {
        return 0;
    }
    return DArray_GetItem(table->buckets[bucket], index);
}
