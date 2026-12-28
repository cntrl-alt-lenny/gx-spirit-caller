#include "../game/ov011_core.h"

/* The two frames of each animation: free and pressed. */
const ButtonLook gOv011_ButtonLooks[BUTTONS] = {
    { 0, 0 }, { 1, 0 }, { 2, 0 }, { 3, 0 }, { 4, 0 },
};

/* The point around which the picture of the island grows, for each area. */
const ZoomCentres gOv011_ZoomCentres = { {
    { 142, 139 }, { 49, 141 }, { 136, 214 }, { 217, 146 }, { 166, 47 },
} };
