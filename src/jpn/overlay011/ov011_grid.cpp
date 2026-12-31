/* The grid of the ground on which the player walks, and the search for a path over it. The search
 * itself is in overlay 0, Ov000_SearchRoute; it calls the functions from Ov011_GetSearch to
 * Ov011_IsSearchStopped.
 *
 * C++ like the original: the compiler writes the function that constructs gOv011_WalkGrid when the
 * overlay is loaded and registers its destructor. */
#include <nitro/mi.h>

extern "C" {
#include "../game/ov011_core.h"

void Ov011_InitGrid(WalkGrid *grid, u32 width, u32 height);
void Ov011_SetBlockedColours(WalkGrid *grid, u32 blocked);
void Ov011_AddGridTiles(WalkGrid *grid, char *path);
int Ov011_GetDistance(RoutePosition a, RoutePosition b);
}

WalkGrid gOv011_WalkGrid;

static inline void clearTiles(WalkGrid *grid) {
    if (grid->tiles) {
        Fill32(0, grid->tiles, grid->capacity * sizeof(GridTile));
        grid->count = 0;
    }
}

/* Frees and clears the list twice, as the original does. */
void Ov011_InitGrid(WalkGrid *grid, u32 width, u32 height) {
    u32 capacity;

    grid->freeTiles();
    grid->freeTiles();
    capacity = width * height;
    grid->tiles = (GridTile *)Memory_AllocForGroup(capacity * sizeof(GridTile), 4, 0);
    grid->capacity = capacity;
    grid->count = 0;
    clearTiles(grid);
    clearTiles(grid);
    grid->blocked = 0;
    grid->width = width;
    grid->height = height;
}

/* The player cannot walk on this tile. */
u32 Ov011_IsTileBlocked(WalkGrid *grid, u32 x, u32 y) {
    return (grid->blocked >> grid->tiles[x + grid->width * y].colour) & 1;
}

void Ov011_GetGridSize(WalkGrid *grid, u32 *width, u32 *height) {
    *width = grid->width;
    *height = grid->height;
}

/* blocked: a bit for each colour */
void Ov011_SetBlockedColours(WalkGrid *grid, u32 blocked) {
    grid->blocked = blocked;
}

/* Reads the tiles out of the map of a background file: the number of each tile is its colour. */
void Ov011_AddGridTiles(WalkGrid *grid, char *path) {
    GraphicsFile *file;
    u32 i;
    u16 *next;
    GridTile tile;

    file = (GraphicsFile *)File_Load(path, 4, 0);
    next = (u16 *)GraphicsFile_GetMap(file);
    for (i = 0; i < grid->width * grid->height; i++) {
        tile.colour = *next & 0x3ff;
        if (grid->count >= grid->capacity) {
            GridTile *old;
            int capacity = grid->capacity * 2;
            int size = capacity * sizeof(GridTile);

            old = grid->tiles;
            grid->tiles = (GridTile *)Memory_AllocForGroup(size, 4, 0);
            Fill32(0, grid->tiles, size);
            Copy32(old, grid->tiles, grid->capacity * sizeof(GridTile));
            Memory_FreeBlock(old);
            grid->capacity = capacity;
        }
        *(u32 *)&grid->tiles[grid->count] = *(u32 *)&tile;      /* as a word, to match */
        grid->count++;
        next++;
    }
    Memory_FreeBlock(file);
}

/* The state of a search that has not found a path yet; 0: it has. The goal is not used. */
RouteSearch *Ov011_GetSearch(RouteFinder *finder, RoutePosition goal) {
    if (finder->isFound) {
        return 0;
    }
    return &finder->search;
}

static inline void setTile(RouteTile *dest, RouteTile tile) {
    dest->x = tile.x;
    dest->y = tile.y;
}

/* The tile of a point. */
void Ov011_GetTile(RouteTile *tile, RoutePosition point) {
    /* The union only makes the compiler store the tile as two halfwords, read them back and
     * copy those. Plain copies, whole or by member, directly or in a helper, give other bytes. */
    union {
        RouteTile tile;
        u16 halves[2];
    } result;

    result.tile.x = point.x >> 16;
    result.tile.y = point.y >> 16;
    tile->x = result.halves[0];
    tile->y = result.halves[1];
}

int Ov011_GetDistance(RoutePosition a, RoutePosition b) {
    int aY = a.y;
    int bY = b.y;
    int dy = bY - aY;
    int dx = b.x - a.x;

    return Ov011_GetLength(dx, dy);
}

/* The distance in tiles, with 12 fraction bits. */
int Ov011_GetTileDistance(RouteTile a, RouteTile b) {
    RoutePosition pointA, pointB;

    pointA.x = FX(a.x);
    pointA.y = FX(a.y);
    pointB.x = FX(b.x);
    pointB.y = FX(b.y);
    return Ov011_GetDistance(pointA, pointB);
}

/* What a step to a tile from the one before costs: less if it gets closer to the goal. The goal is
 * in pixels but the tiles are not, so the original aims at a point 16 times too far away. */
int Ov011_GetStepCost(RouteTile *to, RouteTile *from, RoutePosition goal) {
    RoutePosition fromPoint, toPoint;
    int toX = FX(to->x);
    int fromX = FX(from->x);
    int fromY = FX(from->y);
    int toY = FX(to->y);
    int toDistance, fromDistance;

    fromPoint.x = fromX;
    fromPoint.y = fromY;
    toPoint.x = toX;
    toPoint.y = toY;
    toDistance = Ov011_GetDistance(toPoint, goal);
    fromDistance = Ov011_GetDistance(fromPoint, goal);
    return Ov011_GetDistance(fromPoint, toPoint) - (fromDistance - toDistance);
}

static inline void addNeighbour(RouteNeighbours *list, const RouteNeighbour *neighbour) {
    RouteNeighbour *next;

    if (list->count >= list->capacity) {
        int size;
        int capacity = list->capacity * 2;
        RouteNeighbour *old;

        size = capacity * sizeof(RouteNeighbour);
        old = list->neighbours;
        list->neighbours = (RouteNeighbour *)Memory_AllocForGroup(size, 4, 0);
        Fill32(0, list->neighbours, size);
        Copy32(old, list->neighbours, list->capacity * sizeof(RouteNeighbour));
        Memory_FreeBlock(old);
        list->capacity = capacity;
    }
    next = &list->neighbours[list->count];
    setTile(&next->tile, neighbour->tile);
    next->unk4 = neighbour->unk4;
    next->unk8 = neighbour->unk8;
    list->count++;
}

/* Only the coordinates are initialised before addNeighbour copies the whole record. */
#define ADD_NEIGHBOUR(tileX, tileY) \
    { \
        RouteNeighbour neighbour; \
        \
        neighbour.tile.x = tileX; \
        neighbour.tile.y = tileY; \
        addNeighbour(list, &neighbour); \
    }

/* Makes the list of the tiles around one that are not blocked. */
int Ov011_GetFreeNeighbours(RouteFinder *finder, RouteTile *tile, RouteNeighbours *list) {
    u32 width, height;
    WalkGrid *grid = &gOv011_WalkGrid;

    Ov011_GetGridSize(grid, &width, &height);
    if (list->neighbours) {
        Memory_FreeBlock(list->neighbours);
        list->neighbours = 0;
    }
    list->neighbours = (RouteNeighbour *)Memory_AllocForGroup(8 * sizeof(RouteNeighbour), 4, 0);
    list->capacity = 8;
    list->count = 0;
    if (list->neighbours) {
        Fill32(0, list->neighbours, list->capacity * sizeof(RouteNeighbour));
        list->count = 0;
    }
    if (tile->x < (int)width - 1) {
        if (!Ov011_IsTileBlocked(grid, tile->x + 1, tile->y)) {
            ADD_NEIGHBOUR(tile->x + 1, tile->y);
        }
        if (tile->y > 0 && !Ov011_IsTileBlocked(grid, tile->x + 1, tile->y - 1)) {
            ADD_NEIGHBOUR(tile->x + 1, tile->y - 1);
        }
        if (tile->y < (int)height - 1 && !Ov011_IsTileBlocked(grid, tile->x + 1, tile->y + 1)) {
            ADD_NEIGHBOUR(tile->x + 1, tile->y + 1);
        }
    }
    if (tile->x > 0) {
        if (!Ov011_IsTileBlocked(grid, tile->x - 1, tile->y)) {
            ADD_NEIGHBOUR(tile->x - 1, tile->y);
        }
        if (tile->y > 0 && !Ov011_IsTileBlocked(grid, tile->x - 1, tile->y - 1)) {
            ADD_NEIGHBOUR(tile->x - 1, tile->y - 1);
        }
        if (tile->y < (int)height - 1 && !Ov011_IsTileBlocked(grid, tile->x - 1, tile->y + 1)) {
            ADD_NEIGHBOUR(tile->x - 1, tile->y + 1);
        }
    }
    if (tile->y > 0 && !Ov011_IsTileBlocked(grid, tile->x, tile->y - 1)) {
        ADD_NEIGHBOUR(tile->x, tile->y - 1);
    }
    if (tile->y < (int)height - 1 && !Ov011_IsTileBlocked(grid, tile->x, tile->y + 1)) {
        ADD_NEIGHBOUR(tile->x, tile->y + 1);
    }
    return 1;
}

/* Not 0 would stop the search; here it always goes on to the end. */
int Ov011_IsSearchStopped(void) {
    return 0;
}

void Ov011_CreatePathFinder(RouteFinder **finder) {
    RouteFinder *created = (RouteFinder *)Memory_AllocForGroup(sizeof(RouteFinder), 4, 0);

    Ov000_InitRouteFinder(created);
    *finder = created;
}

/* In the next functions x and y are pixels with 12 fraction bits. */
void Ov011_SetPathStart(RouteFinder *finder, int x, int y) {
    finder->start.x = x;
    finder->start.y = y;
}

void Ov011_GetPathStart(RouteFinder *finder, int *x, int *y) {
    *x = finder->start.x;
    *y = finder->start.y;
}

/* Sets the goal, and forgets the last path. */
static inline void setGoal(RouteSearch *search, RoutePosition goal) {
    search->goal.x = goal.x;
    search->goal.y = goal.y;
    search->isStarted = 0;
    if (search->route != 0) {
        Memory_FreeBlock(search->route);
        search->route = 0;
    }
}

void Ov011_SetPathGoal(RouteFinder *finder, int x, int y) {
    RoutePosition goal;

    goal.x = x;
    goal.y = y;
    setGoal(&finder->search, goal);
    finder->isFound = 0;
}

void Ov011_GetPathGoal(RouteFinder *finder, int *x, int *y) {
    *x = finder->search.goal.x;
    *y = finder->search.goal.y;
}

u32 Ov011_IsPathFound(RouteFinder *finder) {
    return finder->isFound;
}

void Ov011_FindPath(RouteFinder *finder) {
    Ov000_SearchRoute(&finder->search, finder);
}

int Ov011_GetPathTileCount(RouteFinder *finder) {
    return finder->search.routeLength;
}

/* Gives a tile of the path, not a point. With route[index] the registers do not match. */
void Ov011_GetPathTile(RouteFinder *finder, int index, int *x, int *y) {
    *x = *(short *)((char *)finder->search.route + index * 4);
    *y = *(short *)((char *)finder->search.route + index * 4 + 2);
}

void Ov011_LoadWalkGrid(int width, int height, char *path) {
    Ov011_InitGrid(&gOv011_WalkGrid, width, height);
    Ov011_AddGridTiles(&gOv011_WalkGrid, path);
}

void Ov011_SetWalkGridBlockedColours(int blocked) {
    Ov011_SetBlockedColours(&gOv011_WalkGrid, blocked);
}

void Ov011_FreeWalkGrid(void) {
    GridTile *tiles = gOv011_WalkGrid.tiles;

    if (tiles == 0) {
        return;
    }
    Memory_FreeBlock(tiles);
    gOv011_WalkGrid.tiles = 0;
}

/* The random number generator of the OS library. max: 0 for all numbers. */
static inline u32 getRandomNumber(u32 max) {
    gRandom.seed = gRandom.multiplier * gRandom.seed + gRandom.increment;
    return max == 0 ? (u32)(gRandom.seed >> 32)
        : (u32)(((gRandom.seed >> 32) * max) >> 32);
}

/* A tile that is free, as are the four next to it, and that is not at the edge. */
void Ov011_GetRandomFreeTile(int *x, int *y) {
    u32 width, height;
    u32 tileX, tileY;

    Ov011_GetGridSize(&gOv011_WalkGrid, &width, &height);
    for (;;) {
        tileX = getRandomNumber(width - 4);
        tileY = getRandomNumber(height - 4);
        if (Ov011_IsTileBlocked(&gOv011_WalkGrid, tileX + 2, tileY + 2)) {
            continue;
        }
        if (Ov011_IsTileBlocked(&gOv011_WalkGrid, tileX + 3, tileY + 2)) {
            continue;
        }
        if (Ov011_IsTileBlocked(&gOv011_WalkGrid, tileX + 1, tileY + 2)) {
            continue;
        }
        if (Ov011_IsTileBlocked(&gOv011_WalkGrid, tileX + 2, tileY + 3)) {
            continue;
        }
        if (Ov011_IsTileBlocked(&gOv011_WalkGrid, tileX + 2, tileY + 1)) {
            continue;
        }
        break;
    }
    *x = tileX + 2;
    *y = tileY + 2;
}
