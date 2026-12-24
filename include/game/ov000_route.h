/* game/ov000_route.h: the way finder of overlay 0. The map (overlay 11) uses it for the player and
 * has the functions that know the ground.
 *
 * It is the search A*: from the start it opens the neighbours of the best tile again and again,
 * until that is the goal. */
#ifndef GAME_OV000_ROUTE_H_
#define GAME_OV000_ROUTE_H_

#include "scene2d.h"

typedef struct {
    short x, y;
} RouteTile;                        /* 16 pixels wide */
typedef struct {
    int x, y;
} RoutePosition;                    /* pixels, 12 fraction bits */

typedef struct {
    s32 cost : 20;                  /* of the way from the start, and by how much the estimate for
                                     * the rest is higher here than in the first tile */
    u32 isOpen : 1, isClosed : 1, : 10;
    s32 total : 20;                 /* the same as cost, but in the first tile the estimate */
    s32 parent : 12;                /* where the way comes from; -1 the start */
} RouteNodeState;
typedef struct {
    RouteTile tile;
    RouteNodeState state;
} RouteNode;                        /* 12 bytes */

/* Lists that grow to twice their size when they are full. */
typedef struct {
    RouteNode *nodes;
    int count, capacity;
} RouteNodes;
typedef struct {
    int *nodes;                     /* numbers in RouteNodes, the best one last */
    int count, capacity;
} RouteOpenList;
typedef struct {
    u16 *nodes;
    int count, capacity;
} RouteBucket;
typedef struct {
    RouteTile tile;
    int unk4, unk8;
} RouteNeighbour;
typedef struct {
    RouteNeighbour *neighbours;
    int count, capacity;
} RouteNeighbours;

typedef struct {
    RouteNodes nodes;
    RouteOpenList open;             /* 0x0c */
    RouteTile *route;               /* 0x18: the result, from the start to the goal */
    int routeLength, routeCapacity;
    RoutePosition goal;             /* 0x24 */
    u32 isStarted : 1, : 31;
} RouteSearch;                      /* 0x30 bytes */

#define ROUTE_BUCKETS 0x200
#define ROUTE_MAP_WIDTH 32          /* tiles */
typedef struct {
    RoutePosition start;
    RouteSearch search;             /* 0x08 */
    RouteBucket *buckets;           /* 0x38: to find the node of a tile fast */
    u32 bucketCount : 16, width : 16;
    u32 : 8, isFound : 1, : 23;     /* 0x40 */
} RouteFinder;                      /* 0x44 bytes */

extern void Ov000_InitRouteFinder(RouteFinder *finder);
extern int Ov000_SearchRoute(RouteSearch *search, RouteFinder *finder);     /* 1: finished */

extern void Ov000_InitSearch(RouteSearch *search);
extern void Ov000_FreeSearch(RouteSearch *search);
extern void Ov000_BuildRoute(RouteSearch *search, RouteNode *last);
extern int Ov000_PopOpenNode(void *unused, RouteOpenList *open);
extern void Ov000_PushOpenNode(RouteNodes *nodes, RouteOpenList *open, RouteNode *node);
extern void Ov000_ResortOpenNodes(RouteNodes *nodes, RouteOpenList *open, const RouteNode *node);
extern int Ov000_IsOpenListEmpty(const RouteOpenList *open);
extern RouteNode *Ov000_FindNode(RouteFinder *finder, RouteNodes *nodes, RouteTile tile);
extern RouteNode *Ov000_FindOrAddNode(RouteFinder *finder, RouteNodes *nodes, RouteTile tile);
extern RouteNode *Ov000_GetParentNode(RouteNodes *nodes, int node);
extern int Ov000_IsGoal(void *unused, const RouteTile *tile, RoutePosition goal);

/* Of the map: the search when it is not finished, the tile of a position, the distance of two
 * tiles, the cost of a step with the change of the estimate, and the free tiles around one. That
 * estimate is wrong in the original: it takes the goal in pixels but the tile in tiles, so it aims
 * at a point 16 times too far away. */
extern RouteSearch *Ov011_GetSearch(RouteFinder *finder, RoutePosition goal);
extern void Ov011_GetTile(RouteTile *tile, RoutePosition position);
extern int Ov011_GetTileDistance(RouteTile a, RouteTile b);
extern int Ov011_GetStepCost(RouteTile *to, RouteTile *from, RoutePosition goal);
extern int Ov011_GetFreeNeighbours(RouteFinder *finder, RouteTile *tile,
    RouteNeighbours *neighbours);
extern int Ov011_IsSearchStopped(void);         /* always 0; not 0 would stop for this frame */

extern void *Task_PostLocked(int size, int align, int flags);       /* allocates, in fact */
extern unsigned long long _u32_div_f(u32 value, u32 divisor);       /* the high half is the rest */

/* The order of the open list, the highest total first. */
typedef struct {
    int *first, *last;
} SortRange;
typedef struct {
    u8 unk0;                        /* 0; nothing reads it */
} SortOrder;
static inline u32 ComesBefore(RouteNode *nodes, int a, int b) {
    return nodes[a].state.total > nodes[b].state.total;
}
static inline void SortFew(RouteNode *nodes, int *list, int count) {
    int gap, i, j;

    for (gap = 4; gap > 0; gap /= 3) {
        for (i = gap; i < count; i++) {
            for (j = i - gap; j >= 0; j -= gap) {
                int node;
                if (ComesBefore(nodes, list[j], list[j + gap])) {
                    break;
                }
                node = list[j];
                list[j] = list[j + gap];
                list[j + gap] = node;
            }
        }
    }
}
/* Quicksort down to parts of 10, then Shell's sort */
static inline void SortNodes(RouteNode *nodes, int *first, int *end, SortOrder order) {
    SortRange ranges[16];
    int top = 0;

    ranges[top].first = first;
    ranges[top].last = end - 1;
    top++;
    do {
        int *left, *right;
        int *low, *high;
        int count;
        top--;
        low = ranges[top].first;
        high = ranges[top].last;
        if (low >= high) {
            continue;
        }
        count = ((u32)high - (u32)low) / sizeof(int);
        if (count < 10) {
            SortFew(nodes, low, count + 1);
        } else {
            int *pivot = low + (count >> 1);
            left = low - 1;
            right = high + 1;
            for (;;) {
                int node;
                while (ComesBefore(nodes, *++left, *pivot)) {
                }
                while (ComesBefore(nodes, *pivot, *--right)) {
                }
                if (left >= right) {
                    break;
                }
                node = *left;
                *left = *right;
                *right = node;
            }
            ranges[top].first = low;
            ranges[top].last = left - 1;
            ranges[top + 1].first = right + 1;
            ranges[top + 1].last = high;
            top += 2;
        }
    } while (top != 0);
}

#endif /* GAME_OV000_ROUTE_H_ */
