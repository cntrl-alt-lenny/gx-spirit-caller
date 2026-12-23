#include "ov004_wifi.h"

BOOL func_ov004_021ff9f0(const UiRect *rect)
{
    InputWork *work = data_ov004_02293a34;

    if (!work->penDown) {
        return 0;
    }
    if (rect->left > work->point.x) {
        return 0;
    }
    if (rect->right < work->point.x) {
        return 0;
    }
    if (rect->top > work->point.y) {
        return 0;
    }
    return rect->bottom >= work->point.y ? 1 : 0;
}
