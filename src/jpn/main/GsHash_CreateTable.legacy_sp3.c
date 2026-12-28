extern void *GsMem_Alloc(int size);
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern void *DArray_CreateArray(int elemSize, int count, void (*extra)(void *));
extern char gGsHashFileName[], gGsHashTableAssertText[], gGsHashFnAssertText[], gGsHashCompFnAssertText[], gGsHashElemSizeAssertText[], gGsHashBucketCountAssertText[], gGsHashBucketsAssertText[];
#include "../game/buddy_service.h"

HashTable *GsHash_CreateTable(int elemSize, int count, int capacity, HashFunction hash,
                              CompareFunction compare, void (*extra)(void *)) {
    HashTable *obj;
    int i;
    if (hash == 0) Assert_Fail(gGsHashFnAssertText, gGsHashFileName, 0, 0x38);
    if (compare == 0) Assert_Fail(gGsHashCompFnAssertText, gGsHashFileName, 0, 0x39);
    if (elemSize == 0) Assert_Fail(gGsHashElemSizeAssertText, gGsHashFileName, 0, 0x3a);
    if (count == 0) Assert_Fail(gGsHashBucketCountAssertText, gGsHashFileName, 0, 0x3b);
    obj = GsMem_Alloc(sizeof(*obj));
    if (obj == 0) Assert_Fail(gGsHashTableAssertText, gGsHashFileName, 0, 0x3e);
    obj->buckets = GsMem_Alloc(count * sizeof(*obj->buckets));
    if (obj->buckets == 0) Assert_Fail(gGsHashBucketsAssertText, gGsHashFileName, 0, 0x41);
    for (i = 0; i < count; i++) {
        obj->buckets[i] = DArray_CreateArray(elemSize, capacity, extra);
    }
    obj->bucketCount = count;
    obj->disposeItem = extra;
    obj->compare = compare;
    obj->hash = hash;
    return obj;
}

