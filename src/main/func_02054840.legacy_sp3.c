/* func_02054840: make a hash table (func_02054700) whose buckets have room for 4 entries at first. */
typedef int (*HashFunction)(void *entry, int buckets);
typedef int (*CompareFunction)(void *a, void *b);
typedef void (*FreeFunction)(void *entry);

extern void *func_02054700(int size, int buckets, int capacity, HashFunction hash,
                           CompareFunction compare, FreeFunction release);

void *func_02054840(int size, int buckets, HashFunction hash, CompareFunction compare,
                    FreeFunction release) {
    return func_02054700(size, buckets, 4, hash, compare, release);
}
