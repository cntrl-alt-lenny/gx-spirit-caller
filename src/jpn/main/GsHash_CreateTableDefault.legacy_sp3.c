/* GsHash_CreateTableDefault: make a hash table (GsHash_CreateTable) whose buckets have room for 4 entries at first. */
#include "../game/datagrams.h"

HashTable *GsHash_CreateTableDefault(int size, int buckets, HashFunction hash, CompareFunction compare,
                    void (*release)(void *)) {
    return GsHash_CreateTable(size, buckets, 4, hash, compare, release);
}
