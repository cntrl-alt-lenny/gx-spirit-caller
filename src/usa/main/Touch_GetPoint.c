#include "../game/scene2d.h"
#include "../game/touch.h"

void Touch_GetPoint(int *x, int *y) {
    *x = gTouchState.x;
    *y = gTouchState.y;
}
