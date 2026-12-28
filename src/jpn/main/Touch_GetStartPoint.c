#include "../game/touch.h"

void Touch_GetStartPoint(int *x, int *y) {
    *x = gTouchState.startX;
    *y = gTouchState.startY;
}
