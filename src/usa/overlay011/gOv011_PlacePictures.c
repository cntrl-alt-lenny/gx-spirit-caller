#include "../game/ov011_core.h"

extern char gOv011_PathSatelliteNsbmd[], gOv011_PathSatelliteNsbca[], gOv011_PathSatelliteNsbma[];
extern char gOv011_PathEmpty[];

/* The picture for each place of an area on the upper screen; see PLACE_PICTURE. The tables
 * behind it have no names of their own. */
const PlacePictures gOv011_PlacePictures = {
    .pictures = {
        { 0x00, 0x20, 0x01, 0x00, 0x00, 0x06 },
        { 0x02, 0x18 },                         /* Duel Academy, Blue Dorm */
        { 0x0f, 0x25, 0x44 },                   /* Red Dorm, Power Plant, Light House */
        { 0x16, 0x1b, 0x31 },                   /* Blue Girls' Dorm, Yellow Dorm, Old Castle */
        { 0x47, 0x28, 0x29 },                   /* Hot Springs, Coliseum, Seven Spirit Gates */
        { 0x1e, 0x26 },                         /* Haunted Dorm, Dried Well */
    },
    .cameraPoints = {
        { 0, 0, 0xa000 }, { -0x5000, 0x400, 0 }, { 0, 0x800, -0xf000 }, { 0xa000, 0xc00, 0 },
    },
    .unused = {
        gOv011_PathSatelliteNsbmd, gOv011_PathSatelliteNsbca, gOv011_PathSatelliteNsbma,
        gOv011_PathEmpty,
    },
};
