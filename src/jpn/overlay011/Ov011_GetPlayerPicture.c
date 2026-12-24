#include "../game/ov011_core.h"

/* Where the player is, for a command of the scripts: returns the picture for it, and in spot the
 * colour of the place, or the spot when no place is touched.
 *
 * The colour of a place counts as its number, which is wrong for three of them: the Light House
 * gets picture 0, Seven Spirit Gates that of the Coliseum, and Dried Well that of the Haunted
 * Dorm. */
int Ov011_GetPlayerPicture(int *area, int *spot) {
    MapWork *map = &gOv011_Map;
    int colour = Ov011_GetHitMapColour(data_ov011_021d3f20.work.playerX >> 12,
        data_ov011_021d3f20.work.playerY >> 12) & 0xf;

    *area = data_ov011_021d3f20.work.area;
    if (data_ov011_021d3f20.work.touchedPlace != 0) {
        *spot = map->touchedPlace;
        return gOv011_PlacePicturesFrom1[map->area][map->touchedPlace & 0xf];
    }
    *spot = colour;
    return SPOT_PICTURES_AT_0[map->area][colour - 1];
}
