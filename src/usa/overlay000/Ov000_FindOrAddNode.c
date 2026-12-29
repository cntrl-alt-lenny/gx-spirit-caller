#include <nitro/mi.h>

#include "../game/ov000_route.h"

static inline void SetTile(RouteTile *dest, RouteTile tile) {
    dest->x = tile.x;
    dest->y = tile.y;
}

RouteNode *Ov000_FindOrAddNode(RouteFinder *finder, RouteNodes *nodes, RouteTile tile) {
    RouteNode *found = Ov000_FindNode(finder, nodes, tile);
    RouteNode node;
    RouteNode *dest;
    u16 index;
    RouteBucket *bucket;

    if (found != 0) {
        return found;
    }
    SetTile(&node.tile, tile);
    node.state.isOpen = 0;
    node.state.isClosed = 0;
    node.state.parent = -1;
    if (nodes->count >= nodes->capacity) {
        RouteNode *old = nodes->nodes;
        int capacity = nodes->capacity * 2;
        nodes->nodes = Memory_AllocForGroup(capacity * sizeof(RouteNode), 4, 0);
        Fill32(0, nodes->nodes, capacity * sizeof(RouteNode));
        Copy32(old, nodes->nodes, nodes->capacity * sizeof(RouteNode));
        Memory_FreeBlock(old);
        nodes->capacity = capacity;
    }
    dest = &nodes->nodes[nodes->count];
    SetTile(&dest->tile, node.tile);
    dest->state = node.state;
    nodes->count++;
    index = nodes->count - 1;
    bucket = &finder->buckets[_u32_div_f(node.tile.y * finder->width + node.tile.x,
        finder->bucketCount) >> 32];
    if (bucket->count >= bucket->capacity) {
        int capacity = bucket->capacity * 2;
        u16 *old = bucket->nodes;
        bucket->nodes = Memory_AllocForGroup(capacity * sizeof(u16), 4, 0);
        Fill32(0, bucket->nodes, capacity * sizeof(u16));
        Copy32(old, bucket->nodes, bucket->capacity * sizeof(u16));
        Memory_FreeBlock(old);
        bucket->capacity = capacity;
    }
    bucket->nodes[bucket->count] = index;
    bucket->count++;
    return nodes->nodes + nodes->count - 1;
}
