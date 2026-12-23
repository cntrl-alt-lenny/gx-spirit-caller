/* func_020547cc: make a hash table (func_0205468c) whose buckets have room for 4 entries at first. */
typedef int (*HashFunction)(void *entry, int buckets);
typedef int (*CompareFunction)(void *a, void *b);
typedef void (*FreeFunction)(void *entry);

extern void *func_0205468c(int size, int buckets, int capacity, HashFunction hash,
                           CompareFunction compare, FreeFunction release);

void *func_020547cc(int size, int buckets, HashFunction hash, CompareFunction compare,
                    FreeFunction release) {
    return func_0205468c(size, buckets, 4, hash, compare, release);
}
