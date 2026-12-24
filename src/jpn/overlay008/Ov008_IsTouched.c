#include "../game/ov008_core.h"

/* Is the touched point in this rectangle? */
int Ov008_IsTouched(int left, int top, int right, int bottom) {
    int x, y;

    Touch_GetPoint(&x, &y);
    if (left <= x && right > x && top <= y && bottom > y) {
        return 1;
    }
    return 0;
}
