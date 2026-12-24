/* The figure of the player: where it stands and how it walks along the path. */
#include "../game/ov011_core.h"

/* Puts the player on the entrance of the chosen area, or on the island on the area where the player
 * is; the target too. */
void Ov011_PlacePlayer(void) {
    MapWork *map = &gOv011_Map;
    const MapPoint *point;
    int x, y;

    if (data_ov011_021d3f20.work.view == VIEW_AREA) {
        point = &gOv011_AreaEntrances[map->area - 1];
    } else {
        point = &gOv011_IslandPositions[map->playerArea - 1];
    }
    x = FX(point->x);
    map->playerX = x;
    y = FX(point->y);
    map->playerY = y;
    map->pathTime = PATH_END;
    map->hasPath = 0;
    map->targetX = x;
    map->targetY = y;
}

/* Opens an area with the player at a point of it, in pixels. */
void Ov011_EnterAreaAt(int area, int x, int y) {
    data_ov011_021d3f20.work.playerArea = area;
    data_ov011_021d3f20.work.area = data_ov011_021d3f20.work.playerArea;
    Ov011_OpenView(VIEW_AREA);
    x = FX(x);
    y = FX(y);
    data_ov011_021d3f20.work.playerX = x;
    data_ov011_021d3f20.work.playerY = y;
    data_ov011_021d3f20.work.pathTime = PATH_END;
    data_ov011_021d3f20.work.hasPath = 0;
    data_ov011_021d3f20.work.targetX = x;
    data_ov011_021d3f20.work.targetY = y;
    Ov011_CentreOnTarget();
}

/* The Red Dorm, where the room of the player is, is the first place of the West. */
void Ov011_PutPlayerAtRedDorm(void) {
    int x = FX(gOv011_WestArea.entrances[0].x);
    int y = FX(gOv011_WestArea.entrances[0].y);

    data_ov011_021d3f20.work.playerX = x;
    data_ov011_021d3f20.work.playerY = y;
    data_ov011_021d3f20.work.pathTime = PATH_END;
    data_ov011_021d3f20.work.hasPath = 0;
    data_ov011_021d3f20.work.targetX = x;
    data_ov011_021d3f20.work.targetY = y;
}

void Ov011_StartWalking(void) {
    MapScene *scene = &data_ov011_021d3f20;
    MapWork *map = &gOv011_Map;

    scene->work.walking = WALK_NOW;
    if (scene->work.view == VIEW_ISLAND) {
        map->playerArea = map->area;
    }
}

void Ov011_EndWalking(void) {
    data_ov011_021d3f20.work.walking = WALK_NOT;
}

/* The player is at the end of the path, or there is none. */
int Ov011_HasArrived(void) {
    MapWork *map = &gOv011_Map;

    if (data_ov011_021d3f20.work.walking == WALK_ARRIVED || map->hasPath == 0) {
        return 1;
    }
    return 0;
}

int Ov011_IsNotWalking(void) {
    return data_ov011_021d3f20.work.walking != WALK_NOW;
}

#define PLAYER_SPEED FX(2)          /* pixels in a frame */

/* One frame: moves the player on along the path. */
void Ov011_MovePlayer(void) {
    MapWork *map = &gOv011_Map;
    int distance, lastX, y;
    int x;

    if (Ov011_HasPath() && map->walking) {
        Vec3 point;

        distance = 0;
        Ov000_GetPathPoint(&point, map->path, map->pathTime);
        lastX = point.x;
        y = point.y;
        while (distance < PLAYER_SPEED && map->pathTime < PATH_END) {
            int dx, dy;

            map->pathTime += 8;
            if (map->pathTime > PATH_END) {
                map->pathTime = PATH_END;
            }
            Ov000_GetPathPoint(&point, map->path, map->pathTime);
            dy = y - point.y;
            dx = lastX - point.x;
            distance += Ov011_GetLength(dx, dy);
            lastX = point.x;
            y = point.y;
        }
        x = point.x;
        map->playerX = x;
        map->playerY = point.y;
        if (map->pathTime >= PATH_END) {
            map->walking = WALK_ARRIVED;
        }
    } else {
        x = map->playerX;
        y = map->playerY;
    }
    Ov011_SetPersonPosition(0, x, y);
    Ov011_AnimatePeople();
}
