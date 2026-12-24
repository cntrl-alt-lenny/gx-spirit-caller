#include "../game/ov008_core.h"

/* The position from 0 to max that a point on the vertical scroll bar means. */
void Ov008_GetTouchedScroll(int y, int *position, int max) {
    int distance = y - 58;

    if (y < 58) {
        *position = 0;
    } else if (y >= 121) {
        *position = max;
    } else {
        *position = distance * (max + 1) / 63;
    }
}
