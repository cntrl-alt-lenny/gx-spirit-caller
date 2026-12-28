#include "../game/buddy_service.h"

extern char gGsHashTableAssertText[];
extern char gGsHashFileName[];

/* Adds a copy of the item, or replaces the one with the same key. */
void GsHash_SetItem(HashTable *table, void *item) {
    int bucket;
    int index;

    if (table == 0) {
        Assert_Fail(gGsHashTableAssertText, gGsHashFileName, 0, 0x71);
    }
    if (table == 0) {
        return;
    }

    bucket = table->hash(item, table->bucketCount);

    index = DArray_FindIndex(table->buckets[bucket], item, table->compare, 0, 0);
    if (index == -1) {
        DArray_AppendItem(table->buckets[bucket], item);
    } else {
        DArray_ReplaceItem(table->buckets[bucket], item, index);
    }
}
