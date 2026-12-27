#include "../game/ov011_core.h"

/* Shows the chosen place or spot on the upper screen, for a part of the day or CURRENT_PART;
 * without atOnce it fades over. The harbour has other pictures while a ship is there: which of the
 * two it is depends on the story. */
void Ov011_ShowPictureAt(int partOfDay, int atOnce) {
    MapWork *map = &gOv011_Map;
    int part = SysWork_GetPartOfDay();
    int picture;

    if (partOfDay != CURRENT_PART) {
        part = partOfDay;
    }
    if (map->touchedPlace) {
        if (atOnce) {
            Ov000_SetBackground(1,
                PLACE_PICTURE(map->area, Ov011_FindPlaceByColour(map->touchedPlace)), part);
        } else {
            Ov000_ChangeBackground(1,
                PLACE_PICTURE(map->area, Ov011_FindPlaceByColour(map->touchedPlace)), part);
        }
        return;
    }
    picture = SPOT_PICTURE(map->area, map->highlight);
    if (picture == PICTURE_HARBOUR) {
        if (SysWork_CheckFirstShip() || MapPlace_IsOpen(NUMBER_SHIP_1)) {
            picture = PICTURE_HARBOUR_SHIP_1;
        } else if (SysWork_CheckSecondShip() || MapPlace_IsOpen(NUMBER_SHIP_2)) {
            picture = PICTURE_HARBOUR_SHIP_2;
        }
    }
    if (atOnce) {
        Ov000_SetBackground(1, picture, part);
    } else {
        Ov000_ChangeBackground(1, picture, part);
    }
}

void Ov011_ShowPicture(int atOnce) {
    Ov011_ShowPictureAt(CURRENT_PART, atOnce);
}
