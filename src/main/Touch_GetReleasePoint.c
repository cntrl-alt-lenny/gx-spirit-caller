#include "game/touch.h"

void Touch_GetReleasePoint(int *x, int *y) {
    *x = data_02103d74.releaseX;
    *y = data_02103d74.releaseY;
}
