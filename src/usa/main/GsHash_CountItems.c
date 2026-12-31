/* A failed NULL assertion reports the failure and calls abort. Otherwise sum the bucket sizes. */

#include "../game/hash_table_text.h"
#include "../game/buddy_profiles.h"

#include "../game/buddy_service.h"

int GsHash_CountItems(HashTable *p) {
    int total = 0;
    int i;

    if (p == 0) {
        Assert_Fail(gGsHashTableAssertText, gGsHashFileName, 0, 0x61);
    }
    if (p == 0) {
        return 0;
    }

    for (i = 0; i < p->bucketCount; i++) {
        total += DArray_GetCount(p->buckets[i]);
    }

    return total;
}
