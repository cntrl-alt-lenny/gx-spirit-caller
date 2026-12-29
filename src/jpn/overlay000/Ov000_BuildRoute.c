/* Follows the parents from the goal and writes the tiles in the order of the way. */
#include <nitro/mi.h>

#include "../game/ov000_route.h"

static inline void SetTile(RouteTile *dest, RouteTile tile) {
    dest->x = tile.x;
    dest->y = tile.y;
}

void Ov000_BuildRoute(RouteSearch *search, RouteNode *last) {
    RouteNode *node = last;
    int count = 1;
    int i = 0;

    while (node->state.parent != -1) {
        node = &search->nodes.nodes[node->state.parent];
        count++;
    }
    if (search->route != 0) {
        Memory_FreeBlock(search->route);
        search->route = 0;
    }
    search->route = Memory_AllocForGroup(count * sizeof(RouteTile), 4, 0);
    search->routeCapacity = count;
    search->routeLength = 0;
    if (search->route != 0) {
        Fill32(0, search->route, search->routeCapacity * sizeof(RouteTile));
        search->routeLength = 0;
    }
    search->routeLength = count;
    SetTile(&search->route[count - 1], last->tile);
    i++;
    while (last->state.parent != -1) {
        RouteNode *parent = &search->nodes.nodes[last->state.parent];
        i++;
        SetTile(&search->route[count - i], parent->tile);
        last = parent;
    }
}
