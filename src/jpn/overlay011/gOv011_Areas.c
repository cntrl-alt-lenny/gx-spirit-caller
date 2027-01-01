#include "../game/ov011_core.h"

/* The sections of each route, counted from 1: a line for the area where it starts, in it an entry
 * for each goal. Negative: the section is walked backwards. 0 ends the route. */
const AreaRoutes gOv011_AreaRoutes = { {
    { { 0 }, { -2, -1 }, { -2, 3, 4 }, { -2, 3, 5 }, { -2, 3, 5, 6 } },
    { { 1, 2 }, { 0 }, { 1, 3, 4 }, { 1, 3, 5 }, { 1, 3, 5, 6 } },
    { { -4, -3, 2 }, { -4, -3, -1 }, { 0 }, { -4, 5 }, { -4, 5, 6 } },
    { { -5, -3, 2 }, { -5, -3, -1 }, { -5, 4 }, { 0 }, { 6 } },
    { { -6, -5, -3, 2 }, { -6, -5, -3, -1 }, { -6, -5, 4 }, { -6 }, { 0 } },
} };

/* Island paths in pixels. A negative section number in gOv011_AreaRoutes reverses the walk. */
const MapPoint gOv011_RouteSections[6][6] = {
    { { 53, 149 }, { 73, 174 }, { 87, 171 }, { 103, 170 }, { -1, -1 } },
    { { 103, 170 }, { 127, 143 }, { -1, -1 } },
    { { 103, 170 }, { 117, 181 }, { -1, -1 } },
    { { 117, 181 }, { 123, 196 }, { 115, 212 }, { -1, -1 } },
    { { 117, 181 }, { 149, 182 }, { 175, 192 }, { 228, 155 }, { -1, -1 } },
    { { 228, 155 }, { 223, 126 }, { 213, 98 }, { 208, 43 }, { 170, 36 }, { -1, -1 } },
};

/* Places in order from AREA_CENTRE to AREA_NORTH. */
const MapArea gOv011_Areas[AREAS] = {
    {
        2, { PLACE_DUEL_ACADEMY, PLACE_BLUE_DORM },
        { { 214, 151 }, { 241, 385 } },
        { { 270, 159 }, { 249, 385 } },
        { 0x11, 0x12 },
        { { 217, 220 }, { 250, 408 } }
    },
    {
        3, { PLACE_RED_DORM, PLACE_POWER_PLANT, PLACE_LIGHT_HOUSE },
        { { 186, 225 }, { 364, 160 }, { 82, 370 } },
        { { 186, 225 }, { 364, 160 }, { 82, 370 } },
        { 0x11, 0x12, 0x16 },
        { { 216, 228 }, { 355, 179 }, { 72, 385 } }
    },
    {
        3, { PLACE_GIRLS_DORM, PLACE_YELLOW_DORM, PLACE_OLD_CASTLE },
        { { 426, 166 }, { 179, 219 }, { 298, 160 } },
        { { 426, 166 }, { 179, 211 }, { 298, 160 } },
        { 0x11, 0x12, 0x13 },
        { { 427, 176 }, { 189, 231 }, { 296, 173 } }
    },
    {
        3, { PLACE_HOT_SPRINGS, PLACE_COLISEUM, PLACE_SPIRIT_GATES },
        { { 262, 54 }, { 104, 204 }, { 79, 328 } },
        { { 266, 42 }, { 104, 196 }, { 75, 324 } },
        { 0x11, 0x12, 0x22 },
        { { 262, 71 }, { 104, 217 }, { 100, 326 } }
    },
    {
        2, { PLACE_HAUNTED_DORM, PLACE_DRIED_WELL },
        { { 436, 346 }, { 120, 396 } },
        { { 436, 346 }, { 124, 392 } },
        { 0x11, 0x21 },
        { { 446, 368 }, { 125, 405 } }
    },
};
