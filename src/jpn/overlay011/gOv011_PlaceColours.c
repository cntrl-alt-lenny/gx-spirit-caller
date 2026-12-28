#include "../game/ov011_core.h"

/* MapArea.colours and MapArea.entrances of AREA_CENTRE: the 40 bytes at 0x4a of gOv011_Areas, like
 * gOv011_PlaceX. */
const u8 gOv011_PlaceColours[AREA_PLACES + sizeof(PixelPoint) * AREA_PLACES] = {
    0x11, 0x12, 0, 0, 0, 0, 0, 0,
    /* {217, 220} and {250, 408}, as pairs of bytes */
    217, 0, 220, 0, 250, 0, 0x98, 0x01,
};
