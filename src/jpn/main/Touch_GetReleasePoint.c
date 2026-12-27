#include "../game/touch.h"

void Touch_GetReleasePoint(int *x, int *y) {
    *x = data_02103c94.releaseX;
    *y = data_02103c94.releaseY;
}
