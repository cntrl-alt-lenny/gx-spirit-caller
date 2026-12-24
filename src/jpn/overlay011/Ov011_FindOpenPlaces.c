/* The places of an area: buildings that the player can touch and enter. */
#include "../game/ov011_core.h"

/* Finds out which places of the area are open: a bit for each. */
void Ov011_FindOpenPlaces(int area) {
    u32 open = MapPlace_GetOpenNow();
    u32 unused, first;

    --area;
    unused = 32 - gOv011_Areas[area].count;
    first = gOv011_FirstPlaces[area] - 1;
    open >>= first;
    open &= 0xffffffffU >> unused;
    data_ov011_021d3f20.work.openPlaces = open;
}

/* MapWork.area counts from 1 and gOv011_Areas from 0, so in the next two functions the pointer is
 * one area too far and the members lie before it. The loops have to be like this to match. */
#define FROM_NEXT(member) ((int)&((MapArea *)0)->member - (int)sizeof(MapArea))

/* The index in the area of the place that has this colour in the hit map, or -1. */
int Ov011_FindPlaceByColour(int colour) {
    int area = data_ov011_021d3f20.work.area;
    int i = 0;

    if (i < gOv011_AreasFrom1[area].count) {
        const u8 *next = (const u8 *)&gOv011_Areas[area];
        const u8 *entry = next;

        do {
            if (colour == entry[FROM_NEXT(colours)]) {
                return i;
            }
            i++;
            entry++;
        } while (i < next[FROM_NEXT(count)]);
    }
    return -1;
}

/* The same for the number that a place has in main. */
int Ov011_FindPlaceByNumber(int number) {
    int place = number - PLACE_NUMBER;
    int area = data_ov011_021d3f20.work.area;
    int i = 0;

    if (i < gOv011_AreasFrom1[area].count) {
        const u8 *next = (const u8 *)&gOv011_Areas[area];
        const u8 *entry = next;

        do {
            if (place == entry[FROM_NEXT(places)]) {
                return i;
            }
            i++;
            entry++;
        } while (i < next[FROM_NEXT(count)]);
    }
    return -1;
}

/* Gives the middle of a place, and returns its colour in the hit map; 0: it is not in the area. */
int Ov011_GetPlaceTarget(int number, int *x, int *y) {
    int area = data_ov011_021d3f20.work.area - 1;
    int index = Ov011_FindPlaceByNumber(number);

    if (index != -1) {
        *x = FX(PLACE_X(area, index));
        *y = FX(PLACE_Y(area, index));
        return PLACE_COLOUR(area, index);
    }
    return 0;
}

/* Draws the open places, one of them with its outline: that under the pen, or under the target
 * while a direction key is held. It is the touched place then. */
void Ov011_DrawPlaces(void) {
    MapWork *map = &gOv011_Map;
    int area = data_ov011_021d3f20.work.area - 1;
    int bit = 1;
    int x, y;
    int position[2];
    int touched;
    int i;

    if (data_ov011_021d3f20.work.step == STEP_READY && Ov011_IsPenDown() != 0
            && Ov011_GetTouchedButton() == 0) {
        Touch_GetPoint(&x, &y);
        x += map->scroll.x >> 12;
        y += map->scroll.y >> 12;
        touched = Ov011_GetHitMapColour(x, y);
    } else if (map->step == STEP_READY
            && (gKeys.held & (KEY_RIGHT | KEY_LEFT | KEY_UP | KEY_DOWN))
            && Ov011_GetTouchedButton() == 0) {
        x = map->targetX >> 12;
        y = map->targetY >> 12;
        touched = Ov011_GetHitMapColour(x, y);
    } else {
        touched = map->touchedPlace;
    }
    map->touchedPlace = 0;
    for (i = 0; i < gOv011_Areas[area].count; i++) {
        if (map->openPlaces & bit) {
            position[0] = FX(gOv011_Areas[area].positions[i].x) - map->scroll.x;
            position[1] = FX(gOv011_Areas[area].positions[i].y) - map->scroll.y;
            Ov011_AddPlaceSprites(i * 2, FRAME_RUNNING, 2, 27, position, 0, 0, 0);
            if (touched == gOv011_Areas[area].colours[i]) {
                Ov011_AddPlaceSprites(i * 2 + 1, FRAME_RUNNING, 2, 27, position, 0, 0, 0);
                map->touchedPlace = touched;
            }
        }
        bit <<= 1;
    }
}

/* Two ships in the harbour of the West, by the story. */
void Ov011_DrawShips(void) {
    MapWork *map = &gOv011_Map;
    int open;
    int position[2];

    if (data_ov011_021d3f20.work.area != AREA_WEST) {
        return;
    }
    open = MapPlace_GetOpenNow();
    position[0] = FX(86) - map->scroll.x;
    position[1] = FX(332) - map->scroll.y;
    if (open & OPEN_SHIP_1) {
        Ov011_AddPlaceSprites(ANIMATION_SHIP_1, FRAME_RUNNING, 2, 27, position, 0, 0, 0);
    }
    if (open & OPEN_SHIP_2) {
        Ov011_AddPlaceSprites(ANIMATION_SHIP_2, FRAME_RUNNING, 2, 27, position, 0, 0, 0);
    }
}

void Ov011_UpdatePlaces(void) {
    if (data_ov011_021d3f20.work.view != VIEW_AREA) {
        return;
    }
    Ov011_DrawPlaces();
    Ov011_DrawShips();
}
