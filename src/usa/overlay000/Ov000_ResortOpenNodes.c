/* A node in the open list has become better: sorts the list from its place on. */
#include "../game/ov000_route.h"

static inline u32 IsNodeOfTile(const RouteNode *nodes, const int *node, RouteTile b) {
    const RouteTile *a = &nodes[*node].tile;
    return a->x == b.x && a->y == b.y;
}

void Ov000_ResortOpenNodes(RouteNodes *nodes, RouteOpenList *open, const RouteNode *node) {
    int i;
    int *place;

    for (i = 0; i < open->count; i++) {
        RouteTile tile = node->tile;
        place = open->nodes + i;
        if (IsNodeOfTile(nodes->nodes, place, tile)) {
            SortOrder order = {0};
            SortNodes(nodes->nodes, open->nodes + i, open->nodes + open->count, order);
            return;
        }
    }
}
