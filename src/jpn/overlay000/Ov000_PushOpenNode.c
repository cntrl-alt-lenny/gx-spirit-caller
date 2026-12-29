/* Adds a node to the open list and sorts it. */
#include <nitro/mi.h>

#include "../game/ov000_route.h"

void Ov000_PushOpenNode(RouteNodes *nodes, RouteOpenList *open, RouteNode *node) {
    int index = ((u32)node - (u32)nodes->nodes) / sizeof(RouteNode);

    if (open->count >= open->capacity) {
        int *old = open->nodes;
        int capacity = open->capacity * 2;
        open->nodes = Memory_AllocForGroup(capacity * sizeof(int), 4, 0);
        Fill32(0, open->nodes, capacity * sizeof(int));
        Copy32(old, open->nodes, open->capacity * sizeof(int));
        Memory_FreeBlock(old);
        open->capacity = capacity;
    }
    open->nodes[open->count] = index;
    open->count++;
    {
        SortOrder order = {0};
        int *first = open->nodes;
        SortNodes(nodes->nodes, first, first + open->count, order);
    }
}
