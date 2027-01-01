#include "../game/ov011_strings.h"
#include "../game/ov011_core.h"

/* Nothing refers to these pairs. */
const int data_ov011_021d2f58[4][2] = {
    { 0x1d680, 0x40 }, { 0x8000, 0x200 }, { 0x10000, 0x400 }, { 0x12000, 0x600 },
};

/* The picture for each place of an area on the upper screen; see PLACE_PICTURE. */
const u8 gOv011_PlacePictures[AREAS][AREA_PLACES] = {
    { 0x02, 0x18 },                         /* Duel Academy, Blue Dorm */
    { 0x0f, 0x25, 0x44 },                   /* Red Dorm, Power Plant, Light House */
    { 0x16, 0x1b, 0x31 },                   /* Blue Girls' Dorm, Yellow Dorm, Old Castle */
    { 0x47, 0x28, 0x29 },                   /* Hot Springs, Coliseum, Seven Spirit Gates */
    { 0x1e, 0x26 },                         /* Haunted Dorm, Dried Well */
};

/* Nothing refers to these either. That they are points is a guess from the values. */
const Vec3 data_ov011_021d2fa0[4] = {
    { 0, 0, 0xa000 }, { -0x5000, 0x400, 0 }, { 0, 0x800, -0xf000 }, { 0xa000, 0xc00, 0 },
};

/* A 3D model with its animations, which nothing loads from here. */
char *const gOv011_UnusedSatelliteFiles[14] = {
    gOv011_PathSatelliteNsbmd, gOv011_PathSatelliteNsbca, gOv011_PathSatelliteNsbma,
    gOv011_PathEmpty,
};
