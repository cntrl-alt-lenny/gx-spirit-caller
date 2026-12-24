/* Looks for the way from `start` to `goal`. Answers 1 when it has found it, or had before; 0 when
 * there is none. `search` is always the one inside `finder`. */
#include <nitro/mi.h>
#include <nitro/os_time.h>

#include "../game/ov000_route.h"

static inline void FreeNeighbours(RouteNeighbours *neighbours) {
    if (neighbours->neighbours) {
        Task_InvokeLocked(neighbours->neighbours);
        neighbours->neighbours = 0;
    }
}

static inline RouteNeighbour *PopNeighbour(RouteNeighbours *neighbours) {
    if (neighbours->count == 0) {
        return 0;
    }
    return &neighbours->neighbours[--neighbours->count];
}

static inline int IsNotParent(RouteSearch *search, int node, RouteTile tile) {
    RouteNode *parent = Ov000_GetParentNode(&search->nodes, node);
    if (parent->tile.x != tile.x || parent->tile.y != tile.y) {
        return 1;
    }
    return 0;
}

int Ov000_SearchRoute(RouteSearch *search, RouteFinder *finder) {
    RouteSearch *current = Ov011_GetSearch(finder, finder->search.goal);
    RouteNeighbours neighbours;
    RouteNode candidate;

    if (!current) {
        return 1;
    }
    if (!current->isStarted) {
        RouteBucket *bucket;
        u32 i;
        RouteTile start, goal;
        RouteNode *node;
        Ov000_InitSearch(current);
        for (i = 0; i < finder->bucketCount; i++) {
            bucket = &finder->buckets[i];
            if (bucket->nodes) {
                Fill32(0, bucket->nodes, bucket->capacity * sizeof(u16));
                bucket->count = 0;
            }
        }
        Ov011_GetTile(&start, finder->start);
        node = Ov000_FindOrAddNode(finder, &finder->search.nodes, start);
        node->state.isOpen = 1;
        node->state.isClosed = 0;
        node->state.parent = -1;
        node->state.cost = 0;
        Ov011_GetTile(&goal, current->goal);
        node->state.total = Ov011_GetTileDistance(node->tile, goal);
        Ov000_PushOpenNode(&search->nodes, &current->open, node);
    }
    OS_InitTick();
    while (!Ov000_IsOpenListEmpty(&current->open)) {
        int index = Ov000_PopOpenNode(search, &current->open);
        if (Ov000_IsGoal(current, &search->nodes.nodes[index].tile, finder->search.goal)) {
            Ov000_BuildRoute(search, &search->nodes.nodes[index]);
            finder->isFound = 1;
            Ov000_FreeSearch(search);
            return 1;
        }
        neighbours.neighbours = 0;
        Ov011_GetFreeNeighbours(finder, &search->nodes.nodes[index].tile, &neighbours);
        while (neighbours.count) {
            RouteTile tile = PopNeighbour(&neighbours)->tile;
            RouteNode *best, *node;
            candidate.tile.x = tile.x;
            candidate.tile.y = tile.y;
            if (search->nodes.nodes[index].state.parent != -1
                && !IsNotParent(search, index, candidate.tile)) {
                continue;
            }
            candidate.state.parent = index;
            best = &search->nodes.nodes[index];
            candidate.state.cost = Ov011_GetStepCost(&candidate.tile, &best->tile, search->goal)
                + best->state.cost;
            candidate.state.total = candidate.state.cost;
            node = Ov000_FindOrAddNode(finder, &finder->search.nodes, candidate.tile);
            if (node->state.isOpen && candidate.state.total > node->state.total) {
                continue;
            }
            if (node->state.isClosed && candidate.state.total > node->state.total) {
                continue;
            }
            node->state.isClosed = 0;
            node->state.parent = candidate.state.parent;
            node->state.cost = candidate.state.cost;
            node->state.total = candidate.state.total;
            if (node->state.isOpen) {
                Ov000_ResortOpenNodes(&search->nodes, &current->open, node);
            } else {
                node->state.isOpen = 1;
                Ov000_PushOpenNode(&search->nodes, &current->open, node);
            }
        }
        search->nodes.nodes[index].state.isClosed = 1;
        FreeNeighbours(&neighbours);
        if (Ov011_IsSearchStopped()) {
            FreeNeighbours(&neighbours);
            return 0;
        }
        FreeNeighbours(&neighbours);
    }
    return 0;
}
