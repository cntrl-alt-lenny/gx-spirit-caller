/* The day of the week, the buttons, and the ways between the areas. */
#include "../game/ov011_core.h"

extern char gOv011_PathYoubiNcer[], gOv011_PathYoubiNanr[];
extern char gOv011_PathYoubiNcgr[], gOv011_PathYoubiNclr[];

const SpriteFiles gOv011_WeekdayFiles = {
    gOv011_PathYoubiNcer, gOv011_PathYoubiNanr, gOv011_PathYoubiNcgr, gOv011_PathYoubiNclr,
};

const PixelPoint gOv011_ButtonSizes[BUTTONS] = {
    { 40, 24 }, { 32, 24 }, { 32, 24 }, { 32, 24 }, { 32, 24 },
};

const PixelPoint gOv011_ButtonPositions[BUTTONS] = {
    { 0, 168 }, { 160, 168 }, { 192, 168 }, { 224, 168 }, { 224, 0 },
};

const MapPoint gOv011_AreaEntrances[AREAS] = {
    { 57, 342 }, { 345, 344 }, { 220, 176 }, { 231, 236 }, { 293, 320 },
};

/* The area that each direction key leads to: up, down, right, left. */
const NextAreas gOv011_NextAreas = { {
    { AREA_NORTH, AREA_SOUTH, AREA_EAST, AREA_WEST },           /* AREA_CENTRE */
    { AREA_NORTH, AREA_SOUTH, AREA_CENTRE, AREA_EAST },         /* AREA_WEST */
    { AREA_CENTRE, AREA_NORTH, AREA_EAST, AREA_WEST },          /* AREA_SOUTH */
    { AREA_NORTH, AREA_SOUTH, AREA_WEST, AREA_CENTRE },         /* AREA_EAST */
    { AREA_SOUTH, AREA_CENTRE, AREA_EAST, AREA_WEST },          /* AREA_NORTH */
} };
