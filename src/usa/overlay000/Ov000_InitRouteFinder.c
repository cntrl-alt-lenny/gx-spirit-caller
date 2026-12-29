/* Clears the finder and gives each bucket place for 8 nodes. */
#include <nitro/mi.h>

#include "../game/ov000_route.h"

void Ov000_InitRouteFinder(RouteFinder *finder) {
    RouteBucket *bucket;
    int i;

    Fill32(0, finder, sizeof(*finder));
    finder->buckets = Memory_AllocForGroup(ROUTE_BUCKETS * sizeof(RouteBucket), 4, 0);
    Fill32(0, finder->buckets, ROUTE_BUCKETS * sizeof(RouteBucket));
    for (i = 0; i < ROUTE_BUCKETS; i++) {
        bucket = &finder->buckets[i];
        if (bucket->nodes) {
            Memory_FreeBlock(bucket->nodes);
            bucket->nodes = 0;
        }
        bucket->nodes = Memory_AllocForGroup(8 * sizeof(u16), 4, 0);
        bucket->capacity = 8;
        bucket->count = 0;
        if (bucket->nodes) {
            Fill32(0, bucket->nodes, bucket->capacity * sizeof(u16));
            bucket->count = 0;
        }
    }
    finder->width = ROUTE_MAP_WIDTH;
    finder->bucketCount = ROUTE_BUCKETS;
}
