#include "../game/ov011_core.h"

/* MapArea.centres of AREA_CENTRE: the 32 bytes at 0x2a of gOv011_Areas. The rest of that table is
 * not C yet. These members have names because the code uses their addresses for all areas. */
const u16 gOv011_PlaceX[1] = { 270 };
const u16 gOv011_PlaceY[15] = {
    159,
    249, 385,
};
