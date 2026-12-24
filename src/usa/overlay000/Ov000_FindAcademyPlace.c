/* Which place of the academy has this picture? The store for all others. */
#include "../game/ov013_core.h"

int Ov000_FindAcademyPlace(int picture) {
    switch (picture) {
    case 8:
        return PLACE_STORE;
    case 4:
        return PLACE_REFERENCE_ROOM;
    case 3:
        return PLACE_CLASSROOM;
    case 5:
        return PLACE_CHANCELLORS_OFFICE;
    case 6:
        return PLACE_CROWLERS_OFFICE;
    case 70:
        return PLACE_INFIRMARY;
    case 9:
        return PLACE_OFFICIAL_FIELD;
    case 10:
        return PLACE_PRACTICE_FIELD;
    default:
        return PLACE_STORE;
    }
}
