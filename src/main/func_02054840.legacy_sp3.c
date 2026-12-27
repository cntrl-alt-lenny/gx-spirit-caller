/* func_02054840: make a hash table (GsHash_CreateTable) whose buckets have room for 4 entries at first. */
typedef int (*HashFunction)(void *entry, int buckets);
typedef int (*CompareFunction)(void *a, void *b);
typedef void (*FreeFunction)(void *entry);

extern void *GsHash_CreateTable(int elemSize, int count, int capacity, HashFunction hash,
                           CompareFunction compare, FreeFunction extra);

void *func_02054840(int size, int buckets, HashFunction hash, CompareFunction compare,
                    FreeFunction release) {
    return GsHash_CreateTable(size, buckets, 4, hash, compare, release);
}
