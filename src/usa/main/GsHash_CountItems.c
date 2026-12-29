/* GsHash_CountItems: NULL-assert (warns, falls through), then a SECOND
 * null-check returning 0; accumulate DArray_GetCount(items[i]) over the
 * array. total=0 is hoisted above the assert and reused as its r2=0
 * literal (mov r2,r4). items at +0, count at +0x4. */

#include "../game/buddy_profiles.h"

extern char gGsHashTableAssertText[];   /* -> r0 */
extern char gGsHashFileName[];   /* -> r1 */

#include "../game/buddy_service.h"

int GsHash_CountItems(HashTable *p) {
    int total = 0;
    int i;

    if (p == 0) Assert_Fail(gGsHashTableAssertText, gGsHashFileName, 0, 0x61);
    if (p == 0) return 0;

    for (i = 0; i < p->bucketCount; i++)
        total += DArray_GetCount(p->buckets[i]);

    return total;
}
