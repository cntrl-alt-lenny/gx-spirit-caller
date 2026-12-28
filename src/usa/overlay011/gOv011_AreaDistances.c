#include "../game/ov011_core.h"

/* The length of the way from each area to each other one. */
const int gOv011_AreaDistances[AREAS][AREAS] = {
    { 0, 408730, 369772, 748883, 1406571 },
    { 408730, 0, 476424, 851229, 1506266 },
    { 369772, 476424, 0, 666144, 1323566 },
    { 748883, 851229, 666144, 0, 640654 },
    { 1406571, 1506266, 1323566, 640654, 0 },
};
