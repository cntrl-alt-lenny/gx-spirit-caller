#include "../game/hash_table_text.h"
#include "../game/buddy_service.h"

void GsHash_FreeTable(HashTable *table) {
    int i;

    if (table == 0) {
        Assert_Fail(gGsHashTableAssertText, gGsHashFileName, 0, 0x51);
    }
    if (table == 0) {
        return;
    }

    for (i = 0; i < table->bucketCount; i++) {
        DArray_FreeArray(table->buckets[i]);
    }
    GsMem_Free(table->buckets);
    GsMem_Free(table);
}
