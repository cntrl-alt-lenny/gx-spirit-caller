#include "../game/touch.h"

void Touch_GetReleasePoint(int *x, int *y) {
    *x = gTouchState.releaseX;
    *y = gTouchState.releaseY;
}
