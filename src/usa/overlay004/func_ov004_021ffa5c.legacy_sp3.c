#include "ov004_wifi.h"

BOOL func_ov004_021ffa5c(const UiRect *rect) {
    InputWork *p = data_ov004_02293a34;
    if (!p->penHeld) {
        return 0;
    }
    if (rect->left > p->point.x) {
        return 0;
    }
    if (rect->right < p->point.x) {
        return 0;
    }
    if (rect->top > p->point.y) {
        return 0;
    }
    return rect->bottom >= p->point.y ? 1 : 0;
}
