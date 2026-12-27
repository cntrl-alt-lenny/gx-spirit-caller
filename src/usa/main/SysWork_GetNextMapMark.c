#include "../game/system_calls.h"

/* Include the starting place. Zero means no further mark. */
int SysWork_GetNextMapMark(int start) {
    int place;

    GetSystemWork();
    if (start >= 8) {
        return 0;
    }
    for (place = start; place < 8; place++) {
        if (SysWork_HasMapMark(place) != 0) {
            return place;
        }
    }
    return 0;
}
