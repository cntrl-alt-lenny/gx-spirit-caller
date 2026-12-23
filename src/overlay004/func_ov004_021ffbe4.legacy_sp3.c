#include "ov004_wifi.h"

BOOL func_ov004_021ffbe4(const UiRect *rect) {
    InputWork *s = data_ov004_02293c94;
    if (!s->penRepeat) {
        return 0;
    }
    if (rect->left > s->point.x) {
        return 0;
    }
    if (rect->right < s->point.x) {
        return 0;
    }
    if (rect->top > s->point.y) {
        return 0;
    }
    return rect->bottom >= s->point.y ? 1 : 0;
}
