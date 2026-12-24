/* The path that the player will take: over the island along drawn routes, in an area around what
 * blocks the way. */
#include "../game/ov011_core.h"

/* The colours of the walk maps on which the player cannot walk: 0, 2 and 3. */
#define BLOCKED_COLOURS 0xd

void Ov011_PrepareWalkGrid(void) {
    MapWork *map = &gOv011_Map;

    if (data_ov011_021d3f20.work.view != VIEW_AREA) {
        return;
    }
    Ov011_LoadWalkGrid(GRID_TILES, GRID_TILES, gOv011_WalkMapPaths.walkMaps[map->area]);
    Ov011_SetPathGoal(map->pathFinder, map->playerX, map->playerY);
    {
        int blocked = BLOCKED_COLOURS;

        if (map->area == AREA_SOUTH) {
            blocked ^= 1 << 2;                  /* there colour 2 is free */
        }
        Ov011_SetWalkGridColours(blocked);
    }
}

int Ov011_GetPathLength(void) {
    return data_ov011_021d3f20.work.pathLength;
}

int Ov011_GetAreaDistance(int from, int to) {
    return gOv011_AreaDistances[from - 1][to - 1];
}

int Ov011_MeasurePath(void) {
    MapWork *map = &gOv011_Map;

    if (data_ov011_021d3f20.work.view == VIEW_ISLAND) {
        return Ov011_GetAreaDistance(map->playerArea, map->area);
    } else {
        return Ov000_GetPathLength(map->path, 0, PATH_END, 128);
    }
}

static inline int getPlayerArea(void) {
    return data_ov011_021d3f20.work.playerArea;
}

/* Puts the path to another area together from the sections of its route. A section with a negative
 * number is walked backwards. The first point of every section but the first is left out, as the
 * section before ends there. */
void Ov011_FindPathToArea(int area) {
    MapWork *map = &gOv011_Map;
    int from;
    AreaRoutes routes = gOv011_AreaRoutes;
    signed char *next;
    int done;
    int section;

    from = getPlayerArea();
    next = routes.sections[from - 1][area - 1];
    done = 0;
    if (from == area) {
        return;
    }
    map->pathTime = 0;
    map->pathLength = 0;
    map->hasPath = 1;
    Ov000_InitPath(&map->path, 32);
    while ((section = *next) != 0) {
        int index;
        int point = done > 0;
        int step = 1;

        if (section < 0) {
            int count = 0;

            index = -1 - section;
            while (gOv011_RouteSections[index][count].x != -1) {
                count++;
            }
            step = -1;
            point = count - 1 - (point > 0);
        } else {
            index = section - 1;
        }
        while (gOv011_RouteSections[index][point].x != -1 && point >= 0) {
            Vec3 position;

            position.x = FX(gOv011_RouteSections[index][point].x);
            position.y = FX(gOv011_RouteSections[index][point].y);
            position.z = 0;
            Ov000_AddPathPoint(map->path, position, 0x1000);
            point += step;
        }
        next++;
        done++;
    }
    Ov000_FinishPath(map->path, 1);
    map->pathLength = Ov011_MeasurePath();
}

/* Looks for a path to a point of the area, and makes a curve through the middle of its tiles. There
 * may be none. */
void Ov011_FindPathToPoint(int *point) {
    MapWork *map = &gOv011_Map;
    RouteFinder *finder = data_ov011_021d3f20.work.pathFinder;
    int count, i;
    Vec3 start, middle, end;

    data_ov011_021d3f20.work.hasPath = 0;
    data_ov011_021d3f20.work.pathTime = 0;
    data_ov011_021d3f20.work.pathLength = 0;
    if (data_ov011_021d3f20.work.playerX == point[0] && map->playerY == point[1]) {
        return;
    }
    Ov011_SetPathStart(map->pathFinder, map->playerX, map->playerY);
    Ov011_SetPathGoal(map->pathFinder, point[0], point[1]);
    Ov011_FindPath(finder);
    if (!Ov011_IsPathFound(finder)) {
        return;
    }
    map->hasPath = 1;
    count = Ov011_GetPathTileCount(finder);
    switch (count) {
    case 1:
    case 2:
        Ov000_InitPath(&map->path, 3);
        Ov011_GetPathStart(finder, &start.x, &start.y);
        Ov011_GetPathGoal(finder, &end.x, &end.y);
        start.z = 0;
        end.z = 0;
        middle.z = 0;
        middle.x = (start.x + end.x) >> 1;
        middle.y = (start.y + end.y) >> 1;
        Ov000_AddPathPoint(map->path, start, 0x1000);
        Ov000_AddPathPoint(map->path, middle, 0x1000);
        Ov000_AddPathPoint(map->path, end, 0x1000);
        break;
    default: {
        Vec3 position;

        Ov000_InitPath(&map->path, count);
        for (i = 0; i < count; i++) {
            if (i == count - 1) {
                Ov011_GetPathGoal(finder, &position.x, &position.y);
            } else if (i == 0) {
                Ov011_GetPathStart(finder, &position.x, &position.y);
            } else {
                Ov011_GetPathTile(finder, i, &position.x, &position.y);
                position.x = FX(TILE_CENTRE(position.x));
                position.y = FX(TILE_CENTRE(position.y));
            }
            position.z = 0;
            Ov000_AddPathPoint(map->path, position, 0x1000);
        }
        break;
    }
    }
    Ov000_FinishPath(map->path, 1);
    map->pathLength = Ov011_MeasurePath();
}

u32 Ov011_HasPath(void) {
    return data_ov011_021d3f20.work.hasPath;
}

void Ov011_ClearPath(void) {
    data_ov011_021d3f20.work.hasPath = 0;
}
