/* The node of a tile, or 0. */
#include "../game/ov000_route.h"

static inline int IsSameTile(const RouteTile *a, const RouteTile *b) {
    if (a->x == b->x && a->y == b->y) {
        return 1;
    }
    return 0;
}

RouteNode *Ov000_FindNode(RouteFinder *finder, RouteNodes *nodes, RouteTile tile) {
    RouteNode *allNodes = nodes->nodes;
    u32 hash = _u32_div_f(tile.x + tile.y * finder->width, finder->bucketCount) >> 32;
    RouteBucket *bucket = &finder->buckets[hash];
    u16 *index = bucket->nodes;
    int i;
    int count = bucket->count;

    for (i = 0; i < count; i++, index++) {
        RouteNode *node = &allNodes[*index];
        RouteTile wanted = tile;
        if (IsSameTile(&node->tile, &wanted)) {
            return node;
        }
    }
    return 0;
}
