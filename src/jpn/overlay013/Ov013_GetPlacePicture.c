#include "../game/ov013_core.h"

/* The picture for the upper screen: a number of /BustupBG/b_bg*. */
int Ov013_GetPlacePicture(int place) {
    switch (place) {
    case PLACE_STORE:
        return 8;
    case PLACE_REFERENCE_ROOM:
        return 4;
    case PLACE_CLASSROOM:
        return 3;
    case PLACE_CHANCELLORS_OFFICE:
        return 5;
    case PLACE_CROWLERS_OFFICE:
        return 6;
    case PLACE_INFIRMARY:
        return 70;
    case PLACE_OFFICIAL_FIELD:
        return 9;
    case PLACE_PRACTICE_FIELD:
        return 10;
    default:
        return 0;
    }
}
